#include "QKDNC.h"

#include "QkdnMessages_m.h"

#include <algorithm>
#include <cmath>
#include <cctype>
#include <filesystem>
#include <fstream>
#include <functional>
#include <iomanip>
#include <limits>
#include <queue>
#include <sstream>
#include <stdexcept>

#include <zip.h>

using namespace omnetpp;

namespace qkdn_centr_sim {

Define_Module(QKDNC);

namespace {

std::string trim(const std::string& text)
{
    size_t begin = 0;
    while (begin < text.size() && std::isspace((unsigned char)text[begin]))
        begin++;
    size_t end = text.size();
    while (end > begin && std::isspace((unsigned char)text[end - 1]))
        end--;
    return text.substr(begin, end - begin);
}

std::vector<std::string> split(const std::string& text, char delimiter)
{
    std::vector<std::string> result;
    std::stringstream ss(text);
    std::string item;
    while (std::getline(ss, item, delimiter))
        result.push_back(trim(item));
    return result;
}

std::vector<std::string> splitWhitespace(const std::string& text)
{
    std::vector<std::string> result;
    std::stringstream ss(text);
    std::string item;
    while (ss >> item)
        result.push_back(item);
    return result;
}

bool tryParseInt(const std::string& text, int& value)
{
    std::string trimmed = trim(text);
    try {
        size_t pos = 0;
        value = std::stoi(trimmed, &pos);
        return pos == trimmed.size();
    }
    catch (...) {
        return false;
    }
}

double parseDoubleOrThrow(const std::string& text, const char *fieldName)
{
    try {
        return std::stod(trim(text));
    }
    catch (const std::exception&) {
        throw cRuntimeError("Invalid %s value '%s' in node workbook", fieldName, text.c_str());
    }
}

std::string xmlUnescape(std::string text)
{
    const std::vector<std::pair<std::string, std::string>> entities = {
        {"&lt;", "<"}, {"&gt;", ">"}, {"&amp;", "&"}, {"&quot;", "\""}, {"&apos;", "'"}
    };
    for (const auto& entity : entities) {
        size_t pos = 0;
        while ((pos = text.find(entity.first, pos)) != std::string::npos) {
            text.replace(pos, entity.first.size(), entity.second);
            pos += entity.second.size();
        }
    }
    return text;
}

std::string readZipEntry(const std::string& zipPath, const char *entryName)
{
    int error = 0;
    zip_t *archive = zip_open(zipPath.c_str(), ZIP_RDONLY, &error);
    if (archive == nullptr)
        throw cRuntimeError("Cannot open xlsx file '%s' (zip error %d)", zipPath.c_str(), error);

    zip_file_t *file = zip_fopen(archive, entryName, ZIP_FL_UNCHANGED);
    if (file == nullptr) {
        zip_close(archive);
        throw cRuntimeError("Cannot read '%s' from xlsx file '%s'", entryName, zipPath.c_str());
    }

    std::string content;
    char buffer[4096];
    zip_int64_t bytesRead = 0;
    while ((bytesRead = zip_fread(file, buffer, sizeof(buffer))) > 0)
        content.append(buffer, (size_t)bytesRead);

    zip_fclose(file);
    zip_close(archive);
    return content;
}

std::vector<std::string> parseSharedStrings(const std::string& xml)
{
    std::vector<std::string> strings;
    size_t pos = 0;
    while ((pos = xml.find("<si", pos)) != std::string::npos) {
        size_t siEnd = xml.find("</si>", pos);
        if (siEnd == std::string::npos)
            break;

        std::string si = xml.substr(pos, siEnd - pos);
        std::string value;
        size_t tPos = 0;
        while ((tPos = si.find("<t", tPos)) != std::string::npos) {
            size_t start = si.find('>', tPos);
            size_t end = si.find("</t>", start);
            if (start == std::string::npos || end == std::string::npos)
                break;
            value += xmlUnescape(si.substr(start + 1, end - start - 1));
            tPos = end + 4;
        }

        strings.push_back(value);
        pos = siEnd + 5;
    }
    return strings;
}

std::string getXmlAttr(const std::string& tag, const char *name)
{
    std::string needle = std::string(name) + "=\"";
    size_t pos = tag.find(needle);
    if (pos == std::string::npos)
        return "";
    pos += needle.size();
    size_t end = tag.find('"', pos);
    if (end == std::string::npos)
        return "";
    return tag.substr(pos, end - pos);
}

std::string columnNameFromCellRef(const std::string& ref)
{
    std::string col;
    for (char ch : ref) {
        if (std::isalpha((unsigned char)ch))
            col += (char)std::toupper((unsigned char)ch);
        else
            break;
    }
    return col;
}

} // namespace

void QKDNC::initialize()
{
    requestMode = par("requestMode").stdstringValue();
    pathSelection = par("pathSelection").stdstringValue();
    bitRateBps = par("bitRateBps").doubleValue();
    trafficEndTime = par("trafficEndTime").doubleValue();

    taskDelayVector.setName("taskDelay");
    taskWorkingDurationVector.setName("taskWorkingDuration");
    taskHopCountVector.setName("taskHopCount");
    cacheWaitVector.setName("cacheWait");

    initTopology();
    parseFixedPairs();
    parseRandomIntervals();

    edgeAvailableTime.assign(edges.size(), SIMTIME_ZERO);
    estimatedQueueDepth.assign(edges.size(), 0);
    activeEdgeSubtasks.assign(edges.size(), 0);
    edgeTaskQueues.assign(edges.size(), {});
    resolveEdgeDisplayChannels();
    controllerCacheBytes.assign(edges.size(), 0);
    maxControllerCacheBytesByEdge.assign(edges.size(), 0);
    edgeUseCount.assign(edges.size(), 0);
    edgeTotalCacheWait.assign(edges.size(), 0.0);
    edgeMaxCacheWait.assign(edges.size(), 0.0);
    edgeCacheWaitSamples.assign(edges.size(), 0);

    scheduleInitialRequests();
}

void QKDNC::handleMessage(cMessage *msg)
{
    auto *completion = dynamic_cast<LinkCompletion *>(msg);
    if (completion != nullptr) {
        handleCompletion(completion);
        delete completion;
        return;
    }

    if (msg->isSelfMessage()) {
        if (msg->getKind() >= FIXED_PAIR_EVENT_BASE && msg->getKind() < RANDOM_PAIR_EVENT) {
            int pairIndex = msg->getKind() - FIXED_PAIR_EVENT_BASE;
            if (pairIndex >= 0 && pairIndex < (int)fixedPairs.size() && simTime().dbl() <= trafficEndTime) {
                const auto& pair = fixedPairs[pairIndex];
                processRequest(pairIndex, pair.first, pair.second, par("fixedKeyBytes").intValue());
                scheduleNextFixedRequest(pairIndex);
            }
        }
        else if (msg->getKind() == RANDOM_PAIR_EVENT && simTime().dbl() <= trafficEndTime) {
            int srcId = nodeIds[intuniform(0, (int)nodeIds.size() - 1)];
            int dstId = randomDifferentNode(srcId);
            int keyBytes = intuniform(par("randomMinKeyBytes").intValue(), par("randomMaxKeyBytes").intValue());
            processRequest(0, srcId, dstId, keyBytes);
            scheduleNextRandomRequest();
        }
        else if (msg->getKind() == WORKING_TRACE_EVENT) {
            if (nextWorkingTraceIndex < (int)workingTrace.size()) {
                const WorkingTraceEntry& entry = workingTrace[nextWorkingTraceIndex];
                processRequest(entry.userId, entry.srcId, entry.dstId, entry.keyBytes);
                nextWorkingTraceIndex++;
                scheduleNextWorkingTraceEntry();
                finishWorkingTraceRunIfDone();
            }
        }
        else if (msg->getKind() >= EDGE_START_EVENT_BASE && msg->getKind() < EDGE_START_EVENT_BASE + (int)edges.size()) {
            handleEdgeStart(msg->getKind() - EDGE_START_EVENT_BASE);
        }
        delete msg;
        return;
    }

    delete msg;
}

void QKDNC::finish()
{
    recordScalar("generatedTasks", generatedTasks);
    recordScalar("completedTasks", completedTasks);
    recordScalar("droppedTasks", droppedTasks);
    recordScalar("avgTaskDelay", completedTasks == 0 ? 0 : totalDelay / completedTasks);
    recordScalar("maxTaskDelay", maxDelay);
    recordScalar("avgTaskWorkingDuration", completedTasks == 0 ? 0 : totalTaskWorkingDuration / completedTasks);
    recordScalar("maxTaskWorkingDuration", maxTaskWorkingDuration);
    recordScalar("avgCacheWait", cacheWaitSamples == 0 ? 0 : totalCacheWait / cacheWaitSamples);
    recordScalar("maxCacheWait", maxCacheWait);
    recordScalar("maxControllerCacheBytesTotal", maxControllerCacheBytesTotal);
    recordScalar("maxControllerCacheBytesOnSingleEdge", maxControllerCacheBytesOnSingleEdge);

    for (size_t i = 0; i < edges.size(); ++i) {
        std::string prefix = "edge" + std::to_string(edges[i].edgeId) + ".";
        recordScalar((prefix + "useCount").c_str(), edgeUseCount[i]);
        recordScalar((prefix + "estimatedQueueDepthAtEnd").c_str(), estimatedQueueDepth[i]);
        recordScalar((prefix + "maxCacheBytes").c_str(), maxControllerCacheBytesByEdge[i]);
        recordScalar((prefix + "avgCacheWait").c_str(),
                edgeCacheWaitSamples[i] == 0 ? 0 : edgeTotalCacheWait[i] / edgeCacheWaitSamples[i]);
        recordScalar((prefix + "maxCacheWait").c_str(), edgeMaxCacheWait[i]);
    }
}

void QKDNC::initTopology()
{
    loadNodes(par("nodeFile").stdstringValue());
    loadEdges(par("edgeFile").stdstringValue());

    int maxNodeId = 0;
    for (const auto& node : nodes)
        maxNodeId = std::max(maxNodeId, node.nodeId);
    for (const auto& edge : edges)
        maxNodeId = std::max(maxNodeId, std::max(edge.srcId, edge.dstId));

    adjacency.assign(maxNodeId + 1, {});
    for (int i = 0; i < (int)edges.size(); ++i) {
        const EdgeInfo& e = edges[i];
        if (!isKnownNode(e.srcId) || !isKnownNode(e.dstId))
            throw cRuntimeError("Edge %d references unknown node id %d or %d", e.edgeId, e.srcId, e.dstId);
        adjacency[e.srcId].push_back({e.dstId, i});
        adjacency[e.dstId].push_back({e.srcId, i});
    }

    drawTopologyOnCanvas();
}

void QKDNC::loadNodes(const std::string& path)
{
    std::string sharedXml = readZipEntry(path, "xl/sharedStrings.xml");
    std::string sheetXml = readZipEntry(path, "xl/worksheets/sheet1.xml");
    std::vector<std::string> sharedStrings = parseSharedStrings(sharedXml);

    nodes.clear();
    nodeIds.clear();
    nodeGateIndexById.clear();

    size_t rowPos = 0;
    while ((rowPos = sheetXml.find("<row", rowPos)) != std::string::npos) {
        size_t rowTagEnd = sheetXml.find('>', rowPos);
        size_t rowEnd = sheetXml.find("</row>", rowTagEnd);
        if (rowTagEnd == std::string::npos || rowEnd == std::string::npos)
            break;

        std::string row = sheetXml.substr(rowTagEnd + 1, rowEnd - rowTagEnd - 1);
        std::map<std::string, std::string> cells;
        size_t cellPos = 0;
        while ((cellPos = row.find("<c", cellPos)) != std::string::npos) {
            size_t tagEnd = row.find('>', cellPos);
            size_t cellEnd = row.find("</c>", tagEnd);
            if (tagEnd == std::string::npos)
                break;

            std::string cellTag = row.substr(cellPos, tagEnd - cellPos + 1);
            std::string ref = getXmlAttr(cellTag, "r");
            std::string type = getXmlAttr(cellTag, "t");
            std::string value;

            if (cellEnd != std::string::npos) {
                std::string cellBody = row.substr(tagEnd + 1, cellEnd - tagEnd - 1);
                size_t vStart = cellBody.find("<v>");
                size_t vEnd = cellBody.find("</v>", vStart);
                if (vStart != std::string::npos && vEnd != std::string::npos)
                    value = cellBody.substr(vStart + 3, vEnd - vStart - 3);

                if (type == "s" && !value.empty()) {
                    int idx = std::stoi(value);
                    if (idx >= 0 && idx < (int)sharedStrings.size())
                        value = sharedStrings[idx];
                }
            }

            if (!ref.empty())
                cells[columnNameFromCellRef(ref)] = trim(value);

            cellPos = cellEnd == std::string::npos ? tagEnd + 1 : cellEnd + 4;
        }

        int nodeId = 0;
        if (tryParseInt(cells["A"], nodeId) && nodeId > 0) {
            NodeInfo node;
            node.nodeId = nodeId;
            node.name = cells["B"];
            if (!node.name.empty() && node.name.back() == '\'')
                node.name.pop_back();
            node.latitude = parseDoubleOrThrow(cells["C"], "Latitude");
            node.longitude = parseDoubleOrThrow(cells["D"], "Longitude");
            nodes.push_back(node);
            nodeIds.push_back(nodeId);
            nodeGateIndexById[nodeId] = (int)nodeIds.size() - 1;
        }

        rowPos = rowEnd + 6;
    }

    if (nodes.empty())
        throw cRuntimeError("No nodes loaded from xlsx file '%s'", path.c_str());
}

void QKDNC::loadEdges(const std::string& path)
{
    std::ifstream in(path);
    if (!in.is_open())
        throw cRuntimeError("Cannot open edgeFile '%s'", path.c_str());

    edges.clear();
    std::stringstream buffer;
    buffer << in.rdbuf();
    std::string content = buffer.str();

    if (content.find('(') != std::string::npos) {
        size_t pos = 0;
        int edgeId = 1;
        while ((pos = content.find('(', pos)) != std::string::npos) {
            size_t comma = content.find(',', pos);
            size_t close = content.find(')', pos);
            if (comma == std::string::npos || close == std::string::npos || comma > close)
                throw cRuntimeError("Invalid parenthesized edge tuple in '%s' near offset %d", path.c_str(), (int)pos);

            int srcId = 0;
            int dstId = 0;
            if (!tryParseInt(content.substr(pos + 1, comma - pos - 1), srcId) ||
                    !tryParseInt(content.substr(comma + 1, close - comma - 1), dstId))
                throw cRuntimeError("Invalid node id in parenthesized edge tuple in '%s' near offset %d", path.c_str(), (int)pos);

            edges.push_back({edgeId++, srcId, dstId});
            pos = close + 1;
        }

        if (edges.empty())
            throw cRuntimeError("No edges loaded from edgeFile '%s'.", path.c_str());
        return;
    }

    std::stringstream lines(content);
    std::string line;
    int lineNo = 0;
    while (std::getline(lines, line)) {
        lineNo++;
        line = trim(line);
        if (line.empty() || line[0] == '#')
            continue;

        std::vector<std::string> fields = line.find(',') != std::string::npos ? split(line, ',') : splitWhitespace(line);
        int edgeId = 0;
        int srcId = 0;
        int dstId = 0;
        bool ok = false;

        if (fields.size() >= 5)
            ok = tryParseInt(fields[0], edgeId) && tryParseInt(fields[1], srcId) && tryParseInt(fields[3], dstId);
        else if (fields.size() >= 3)
            ok = tryParseInt(fields[0], edgeId) && tryParseInt(fields[1], srcId) && tryParseInt(fields[2], dstId);

        if (!ok) {
            if (lineNo == 1)
                continue;
            throw cRuntimeError("Invalid edge line %d in '%s': %s", lineNo, path.c_str(), line.c_str());
        }

        edges.push_back({edgeId, srcId, dstId});
    }

    if (edges.empty())
        throw cRuntimeError("No edges loaded from edgeFile '%s'. The file is currently empty or only contains a header.", path.c_str());
}

void QKDNC::drawTopologyOnCanvas()
{
    if (nodes.empty() || edges.empty())
        return;

    double minLat = nodes.front().latitude;
    double maxLat = nodes.front().latitude;
    double minLon = nodes.front().longitude;
    double maxLon = nodes.front().longitude;
    for (const auto& node : nodes) {
        minLat = std::min(minLat, node.latitude);
        maxLat = std::max(maxLat, node.latitude);
        minLon = std::min(minLon, node.longitude);
        maxLon = std::max(maxLon, node.longitude);
    }

    placeNodeModules(minLat, maxLat, minLon, maxLon);
}

cFigure::Point QKDNC::mapNodeToCanvas(const NodeInfo& node, double minLat, double maxLat, double minLon, double maxLon) const
{
    const double left = 5;
    const double right = 930;
    const double top = 90;
    const double bottom = 760;
    double x = left + (node.longitude - minLon) / std::max(0.000001, maxLon - minLon) * (right - left);
    double y = top + (maxLat - node.latitude) / std::max(0.000001, maxLat - minLat) * (bottom - top);
    return cFigure::Point(x, y);
}

void QKDNC::placeNodeModules(double minLat, double maxLat, double minLon, double maxLon)
{
    cModule *network = getParentModule();
    for (int i = 0; i < (int)nodes.size(); ++i) {
        cFigure::Point p = mapNodeToCanvas(nodes[i], minLat, maxLat, minLon, maxLon);
        if (cModule *node = network->getSubmodule("node", i)) {
            cDisplayString& disp = node->getDisplayString();
            disp.setTagArg("p", 0, (long)std::lround(p.x));
            disp.setTagArg("p", 1, (long)std::lround(p.y));
            disp.setTagArg("t", 0, nodes[i].name.c_str());
        }
    }
}

void QKDNC::resolveEdgeDisplayChannels()
{
    edgeDisplayChannels.assign(edges.size(), {});
    cModule *network = getParentModule();
    for (int edgeIndex = 0; edgeIndex < (int)edges.size(); ++edgeIndex) {
        const EdgeInfo& edge = edges[edgeIndex];
        auto srcIt = nodeGateIndexById.find(edge.srcId);
        auto dstIt = nodeGateIndexById.find(edge.dstId);
        if (srcIt == nodeGateIndexById.end() || dstIt == nodeGateIndexById.end())
            continue;

        cModule *srcModule = network->getSubmodule("node", srcIt->second);
        cModule *dstModule = network->getSubmodule("node", dstIt->second);
        if (srcModule == nullptr || dstModule == nullptr)
            continue;

        collectEdgeDisplayChannels(edgeIndex, srcModule, dstModule);
        collectEdgeDisplayChannels(edgeIndex, dstModule, srcModule);
        setEdgeBusyVisual(edgeIndex, false);
    }
}

void QKDNC::collectEdgeDisplayChannels(int edgeIndex, cModule *from, cModule *to)
{
    for (cModule::GateIterator it(from); !it.end(); ++it) {
        cGate *gate = *it;
        if (gate->getType() != cGate::OUTPUT || gate->getChannel() == nullptr)
            continue;

        cGate *endGate = gate->getPathEndGate();
        if (endGate != nullptr && endGate->getOwnerModule() == to)
            edgeDisplayChannels[edgeIndex].push_back(gate->getChannel());
    }
}

void QKDNC::scheduleEdgeStart(int edgeIndex, simtime_t startTime)
{
    if (startTime <= simTime()) {
        handleEdgeStart(edgeIndex);
        return;
    }

    auto *start = new cMessage("edgeTaskStart");
    start->setKind(EDGE_START_EVENT_BASE + edgeIndex);
    start->setSchedulingPriority(-1);
    scheduleAt(startTime, start);
}

void QKDNC::handleEdgeStart(int edgeIndex)
{
    if (edgeIndex < 0 || edgeIndex >= (int)edges.size())
        return;

    activeEdgeSubtasks[edgeIndex]++;
    setEdgeBusyVisual(edgeIndex, true);
    EV_INFO << "[Edge " << edges[edgeIndex].edgeId
            << " " << nodeLabel(edges[edgeIndex].srcId) << "<->" << nodeLabel(edges[edgeIndex].dstId)
            << "] active start, activeSubtasks=" << activeEdgeSubtasks[edgeIndex]
            << "\n";
}

void QKDNC::setEdgeBusyVisual(int edgeIndex, bool busy)
{
    if (edgeIndex < 0 || edgeIndex >= (int)edgeDisplayChannels.size())
        return;

    const char *color = busy ? "#ff0000" : "#708090";
    const char *width = busy ? "3" : "1";
    for (cChannel *channel : edgeDisplayChannels[edgeIndex]) {
        if (channel == nullptr)
            continue;
        cDisplayString& disp = channel->getDisplayString();
        disp.setTagArg("ls", 0, color);
        disp.setTagArg("ls", 1, width);
        disp.setTagArg("t", 0, busy ? "busy" : "8kbps");
    }
}

void QKDNC::parseFixedPairs()
{
    fixedPairs.clear();
    std::stringstream ss(par("fixedPairs").stdstringValue());
    std::string token;
    while (ss >> token) {
        auto pos = token.find('-');
        if (pos == std::string::npos)
            continue;
        int src = 0;
        int dst = 0;
        if (!tryParseInt(token.substr(0, pos), src) || !tryParseInt(token.substr(pos + 1), dst))
            throw cRuntimeError("Invalid fixedPairs entry '%s': endpoints must be node ids", token.c_str());
        if (isKnownNode(src) && isKnownNode(dst) && src != dst)
            fixedPairs.push_back({src, dst});
        else
            throw cRuntimeError("Invalid fixedPairs entry '%s': unknown or identical endpoint", token.c_str());
    }
}

void QKDNC::parseRandomIntervals()
{
    randomInterArrivalOptions.clear();
    std::stringstream ss(par("randomInterArrivalOptions").stdstringValue());
    double value = 0;
    while (ss >> value) {
        if (value > 0)
            randomInterArrivalOptions.push_back(value);
    }
    if (randomInterArrivalOptions.empty())
        randomInterArrivalOptions = {10, 30, 60};
}

void QKDNC::scheduleInitialRequests()
{
    if (requestMode == "randomPairs") {
        if (!loadWorkingTrace()) {
            generateWorkingTrace();
            saveWorkingTrace();
        }
        scheduleNextWorkingTraceEntry();
        return;
    }

    simtime_t firstArrival = par("fixedFirstArrival").doubleValue();
    simtime_t initialPairSpacing = par("fixedInitialPairSpacing").doubleValue();
    for (int i = 0; i < (int)fixedPairs.size(); ++i)
        scheduleFixedRequestAt(i, simTime() + firstArrival + i * initialPairSpacing);
}

void QKDNC::scheduleFixedRequestAt(int pairIndex, simtime_t arrivalTime)
{
    auto *msg = new cMessage("fixedUserRequest");
    msg->setKind(FIXED_PAIR_EVENT_BASE + pairIndex);
    scheduleAt(arrivalTime, msg);
}

void QKDNC::scheduleNextFixedRequest(int pairIndex)
{
    double minInterval = par("fixedInterArrivalMin").doubleValue();
    double maxInterval = par("fixedInterArrivalMax").doubleValue();
    simtime_t nextArrival = simTime() + uniform(minInterval, maxInterval);
    if (nextArrival.dbl() > trafficEndTime)
        return;

    scheduleFixedRequestAt(pairIndex, nextArrival);
}

void QKDNC::scheduleNextRandomRequest()
{
    int idx = intuniform(0, (int)randomInterArrivalOptions.size() - 1);
    simtime_t nextArrival = simTime() + randomInterArrivalOptions[idx];
    if (nextArrival.dbl() > trafficEndTime)
        return;

    auto *msg = new cMessage("randomUserRequest");
    msg->setKind(RANDOM_PAIR_EVENT);
    scheduleAt(nextArrival, msg);
}

std::string QKDNC::workingTracePath() const
{
    std::string path = par("workingTraceFile").stdstringValue();
    return path.empty() ? "results/workingTrace.csv" : path;
}

bool QKDNC::loadWorkingTrace()
{
    std::string path = workingTracePath();
    if (!std::filesystem::exists(path))
        return false;

    std::ifstream in(path);
    if (!in.is_open())
        throw cRuntimeError("Cannot read workingTrace file '%s'", path.c_str());

    workingTrace.clear();
    nextWorkingTraceIndex = 0;

    std::string line;
    int lineNo = 0;
    while (std::getline(in, line)) {
        lineNo++;
        line = trim(line);
        if (line.empty())
            continue;
        if (lineNo == 1 && line.find("traceIndex") != std::string::npos)
            continue;

        std::vector<std::string> fields = split(line, ',');
        if (fields.size() < 6)
            throw cRuntimeError("Invalid workingTrace line %d in '%s': expected 6 CSV fields", lineNo, path.c_str());

        WorkingTraceEntry entry;
        if (!tryParseInt(fields[0], entry.traceIndex) ||
                !tryParseInt(fields[2], entry.srcId) ||
                !tryParseInt(fields[3], entry.dstId) ||
                !tryParseInt(fields[4], entry.keyBytes) ||
                !tryParseInt(fields[5], entry.userId))
            throw cRuntimeError("Invalid integer field in workingTrace line %d in '%s'", lineNo, path.c_str());

        try {
            entry.arrivalTime = std::stod(fields[1]);
        }
        catch (const std::exception&) {
            throw cRuntimeError("Invalid arrivalTime in workingTrace line %d in '%s'", lineNo, path.c_str());
        }

        if (!isKnownNode(entry.srcId) || !isKnownNode(entry.dstId) || entry.srcId == entry.dstId)
            throw cRuntimeError("Invalid endpoints in workingTrace line %d in '%s'", lineNo, path.c_str());
        if (entry.keyBytes <= 0)
            throw cRuntimeError("Invalid keyBytes in workingTrace line %d in '%s'", lineNo, path.c_str());

        workingTrace.push_back(entry);
    }

    if (workingTrace.empty())
        throw cRuntimeError("workingTrace file '%s' contains no tasks", path.c_str());

    std::sort(workingTrace.begin(), workingTrace.end(), [](const WorkingTraceEntry& a, const WorkingTraceEntry& b) {
        if (a.arrivalTime != b.arrivalTime)
            return a.arrivalTime < b.arrivalTime;
        return a.traceIndex < b.traceIndex;
    });

    EV_INFO << "[QKDNC] loaded workingTrace file=" << path
            << ", entries=" << workingTrace.size()
            << "\n";
    return true;
}

void QKDNC::generateWorkingTrace()
{
    if (fixedPairs.empty())
        throw cRuntimeError("Cannot generate workingTrace: fixedPairs is empty");

    int traceCount = par("workingTraceTaskCount").intValue();
    int keyBytes = par("fixedKeyBytes").intValue();
    double minInterval = par("fixedInterArrivalMin").doubleValue();
    double maxInterval = par("fixedInterArrivalMax").doubleValue();
    if (traceCount <= 0)
        throw cRuntimeError("workingTraceTaskCount must be positive");
    if (minInterval <= 0 || maxInterval < minInterval)
        throw cRuntimeError("Invalid fixed inter-arrival range: min=%g max=%g", minInterval, maxInterval);

    workingTrace.clear();
    workingTrace.reserve(traceCount);
    nextWorkingTraceIndex = 0;

    std::vector<simtime_t> nextArrival(fixedPairs.size());
    simtime_t firstArrival = par("fixedFirstArrival").doubleValue();
    for (int i = 0; i < (int)fixedPairs.size(); ++i) {
        nextArrival[i] = firstArrival;
        if (i > 0)
            nextArrival[i] += uniform(0, minInterval);
    }

    for (int traceIndex = 0; traceIndex < traceCount; ++traceIndex) {
        int pairIndex = 0;
        for (int i = 1; i < (int)nextArrival.size(); ++i) {
            if (nextArrival[i] < nextArrival[pairIndex])
                pairIndex = i;
        }

        const auto& pair = fixedPairs[pairIndex];
        workingTrace.push_back({traceIndex, pairIndex, pair.first, pair.second, keyBytes, nextArrival[pairIndex]});
        nextArrival[pairIndex] += uniform(minInterval, maxInterval);
    }

    EV_INFO << "[QKDNC] generated workingTrace entries=" << workingTrace.size()
            << ", pairs=" << fixedPairs.size()
            << ", perPairInterval=[" << minInterval << "," << maxInterval << "]"
            << ", keyBytes=" << keyBytes
            << "\n";
}

void QKDNC::saveWorkingTrace() const
{
    std::string path = workingTracePath();

    std::filesystem::path filePath(path);
    if (filePath.has_parent_path())
        std::filesystem::create_directories(filePath.parent_path());

    std::ofstream out(path);
    if (!out.is_open())
        throw cRuntimeError("Cannot write workingTrace file '%s'", path.c_str());

    out << "traceIndex,arrivalTime,srcId,dstId,keyBytes,userId\n";
    out << std::setprecision(12);
    for (const auto& entry : workingTrace) {
        out << entry.traceIndex << ","
            << entry.arrivalTime.dbl() << ","
            << entry.srcId << ","
            << entry.dstId << ","
            << entry.keyBytes << ","
            << entry.userId << "\n";
    }

    EV_INFO << "[QKDNC] saved workingTrace file=" << path << "\n";
}

void QKDNC::scheduleNextWorkingTraceEntry()
{
    if (nextWorkingTraceIndex >= (int)workingTrace.size())
        return;

    const WorkingTraceEntry& entry = workingTrace[nextWorkingTraceIndex];
    auto *msg = new cMessage("workingTraceRequest");
    msg->setKind(WORKING_TRACE_EVENT);
    scheduleAt(entry.arrivalTime, msg);
}

void QKDNC::finishWorkingTraceRunIfDone()
{
    if (requestMode != "randomPairs")
        return;
    if (workingTrace.empty())
        return;
    if (nextWorkingTraceIndex < (int)workingTrace.size())
        return;
    if (!activeTasks.empty())
        return;

    EV_INFO << "[QKDNC] t=" << simTime()
            << " workingTrace completed: processedEntries=" << nextWorkingTraceIndex
            << ", completedTasks=" << completedTasks
            << ", droppedTasks=" << droppedTasks
            << ". Ending simulation.\n";
    endSimulation();
}

void QKDNC::processRequest(int userId, int srcId, int dstId, int keyBytes)
{
    generatedTasks++;
    auto candidates = findAllShortestPaths(srcId, dstId);
    if (candidates.empty()) {
        droppedTasks++;
        EV_WARN << "[QKDNC] t=" << simTime()
                << " request dropped: src=" << nodeLabel(srcId)
                << ", dst=" << nodeLabel(dstId)
                << ", keyBytes=" << keyBytes
                << ", reason=no path\n";
        return;
    }

    std::vector<int> path = choosePath(candidates, keyBytes);
    int taskId = nextTaskId++;

    TaskState state;
    state.taskId = taskId;
    state.userId = userId;
    state.srcId = srcId;
    state.dstId = dstId;
    state.keyBytes = keyBytes;
    state.requestTime = simTime();
    state.pathEdges = path;
    activeTasks[taskId] = state;

    EV_INFO << "[QKDNC] t=" << simTime()
            << " generated taskId=" << taskId
            << ", userPair=" << userId
            << ", src=" << nodeLabel(srcId)
            << ", dst=" << nodeLabel(dstId)
            << ", keyBytes=" << keyBytes
            << ", equivalentShortestPaths=" << candidates.size()
            << ", selectedPath=" << formatPathNodes(path, srcId)
            << ", edgeIds=" << formatPathEdges(path)
            << ", pathSelection=" << pathSelection
            << "\n";

    double productionSeconds = keyBytes * 8.0 / bitRateBps;
    int senderNodeId = srcId;
    for (int edgeIndex : path) {
        int receiverNodeId = otherEndpoint(edgeIndex, senderNodeId);
        if (receiverNodeId < 0)
            throw cRuntimeError("Path reconstruction failed for task %d on edge index %d from node %d", taskId, edgeIndex, senderNodeId);

        edgeUseCount[edgeIndex]++;
        estimatedQueueDepth[edgeIndex]++;
        simtime_t startTime = std::max(edgeAvailableTime[edgeIndex], simTime());
        simtime_t finishTime = startTime + productionSeconds;
        edgeAvailableTime[edgeIndex] = finishTime;
        activeTasks[taskId].edgeStartTime[edgeIndex] = startTime;
        edgeTaskQueues[edgeIndex].push_back({taskId, senderNodeId, receiverNodeId, startTime, finishTime});
        scheduleEdgeStart(edgeIndex, startTime);

        auto *task = new LinkTask("linkTask");
        task->setTaskId(taskId);
        task->setUserId(userId);
        task->setEdgeIndex(edgeIndex);
        task->setEdgeId(edges[edgeIndex].edgeId);
        task->setSrcId(senderNodeId);
        task->setDstId(receiverNodeId);
        task->setKeyBytes(keyBytes);
        task->setRequestTime(simTime());
        task->setProductionStart(startTime);
        task->setProductionFinish(finishTime);
        auto gateIt = nodeGateIndexById.find(senderNodeId);
        if (gateIt == nodeGateIndexById.end())
            throw cRuntimeError("No module index for sender node %d", senderNodeId);
        cModule *sender = getParentModule()->getSubmodule("node", gateIt->second);
        if (sender == nullptr)
            throw cRuntimeError("Missing sender node module for node id %d", senderNodeId);
        sendDirect(task, sender, "controllerIn");

        activeSubtasksBySenderNodeId[senderNodeId]++;
        EV_INFO << "[QKDNC]   dispatch taskId=" << taskId
                << " edge=" << edges[edgeIndex].edgeId
                << " " << nodeLabel(senderNodeId) << "->" << nodeLabel(receiverNodeId)
                << ", senderNode=" << nodeLabel(senderNodeId)
                << ", senderOutstandingSubtasks=" << activeSubtasksBySenderNodeId[senderNodeId]
                << ", linkRate=" << bitRateBps << "bps"
                << ", predictedStart=" << startTime
                << ", predictedFinish=" << finishTime
                << "\n";
        EV_INFO << "[Edge " << edges[edgeIndex].edgeId
                << " " << nodeLabel(edges[edgeIndex].srcId) << "<->" << nodeLabel(edges[edgeIndex].dstId)
                << "] enqueue taskId=" << taskId
                << " " << nodeLabel(senderNodeId) << "->" << nodeLabel(receiverNodeId)
                << ", queueDepth=" << edgeTaskQueues[edgeIndex].size()
                << ", queue=" << formatEdgeQueue(edgeIndex)
                << "\n";

        senderNodeId = receiverNodeId;
    }
}

void QKDNC::handleCompletion(LinkCompletion *completion)
{
    int taskId = completion->getTaskId();
    auto it = activeTasks.find(taskId);
    if (it == activeTasks.end())
        return;

    EV_INFO << "[QKDNC] t=" << simTime()
            << " received completion report taskId=" << taskId
            << ", edge=" << completion->getEdgeId()
            << " " << nodeLabel(completion->getSrcId()) << "->" << nodeLabel(completion->getDstId())
            << ", reporterNode=" << nodeLabel(completion->getSrcId())
            << "\n";

    TaskState& state = it->second;
    int edgeIndex = completion->getEdgeIndex();
    state.completedEdges.insert(edgeIndex);
    state.edgeFinishTime[edgeIndex] = completion->getProductionFinish();
    estimatedQueueDepth[edgeIndex] = std::max(0, estimatedQueueDepth[edgeIndex] - 1);
    if (edgeIndex >= 0 && edgeIndex < (int)activeEdgeSubtasks.size()) {
        activeEdgeSubtasks[edgeIndex] = std::max(0, activeEdgeSubtasks[edgeIndex] - 1);
        if (activeEdgeSubtasks[edgeIndex] == 0)
            setEdgeBusyVisual(edgeIndex, false);
    }
    auto& edgeQueue = edgeTaskQueues[edgeIndex];
    auto queueIt = std::find_if(edgeQueue.begin(), edgeQueue.end(), [&](const EdgeQueueEntry& entry) {
        return entry.taskId == taskId && entry.srcId == completion->getSrcId() && entry.dstId == completion->getDstId();
    });
    if (queueIt != edgeQueue.end())
        edgeQueue.erase(queueIt);
    int senderNodeId = completion->getSrcId();
    auto activeIt = activeSubtasksBySenderNodeId.find(senderNodeId);
    if (activeIt != activeSubtasksBySenderNodeId.end() && activeIt->second > 0)
        activeIt->second--;

    EV_INFO << "[QKDNC] t=" << simTime()
            << " subtask complete taskId=" << taskId
            << ", edge=" << completion->getEdgeId()
            << " " << nodeLabel(completion->getSrcId()) << "->" << nodeLabel(completion->getDstId())
            << ", senderNode=" << nodeLabel(senderNodeId)
            << ", senderOutstandingSubtasksNow=" << activeSubtasksBySenderNodeId[senderNodeId]
            << "\n";
    EV_INFO << "[Edge " << completion->getEdgeId()
            << " " << nodeLabel(edges[edgeIndex].srcId) << "<->" << nodeLabel(edges[edgeIndex].dstId)
            << "] complete taskId=" << taskId
            << ", queueDepthNow=" << edgeTaskQueues[edgeIndex].size()
            << ", activeSubtasksNow=" << activeEdgeSubtasks[edgeIndex]
            << ", queue=" << formatEdgeQueue(edgeIndex)
            << "\n";

    if (state.completedEdges.size() < state.pathEdges.size()) {
        state.cachedEdges.insert(edgeIndex);
        controllerCacheBytes[edgeIndex] += state.keyBytes;
        currentControllerCacheBytesTotal += state.keyBytes;
        maxControllerCacheBytesByEdge[edgeIndex] = std::max(maxControllerCacheBytesByEdge[edgeIndex], controllerCacheBytes[edgeIndex]);
        maxControllerCacheBytesOnSingleEdge = std::max(maxControllerCacheBytesOnSingleEdge, controllerCacheBytes[edgeIndex]);
        maxControllerCacheBytesTotal = std::max(maxControllerCacheBytesTotal, currentControllerCacheBytesTotal);
        sendCacheCommand(edgeIndex, state, false);
        return;
    }

    simtime_t finishTime = simTime();
    double delay = (finishTime - state.requestTime).dbl();
    simtime_t firstStartTime = SimTime::getMaxTime();
    for (int pathEdge : state.pathEdges) {
        auto startIt = state.edgeStartTime.find(pathEdge);
        if (startIt != state.edgeStartTime.end())
            firstStartTime = std::min(firstStartTime, startIt->second);
    }
    double workingDuration = firstStartTime == SimTime::getMaxTime() ? 0.0 : std::max(0.0, (finishTime - firstStartTime).dbl());
    completedTasks++;
    totalDelay += delay;
    maxDelay = std::max(maxDelay, delay);
    totalTaskWorkingDuration += workingDuration;
    maxTaskWorkingDuration = std::max(maxTaskWorkingDuration, workingDuration);
    taskDelayVector.record(delay);
    taskWorkingDurationVector.record(workingDuration);
    taskHopCountVector.record((long)state.pathEdges.size());

    for (int pathEdge : state.pathEdges) {
        simtime_t edgeFinish = state.edgeFinishTime[pathEdge];
        double wait = std::max(0.0, (finishTime - edgeFinish).dbl());
        totalCacheWait += wait;
        maxCacheWait = std::max(maxCacheWait, wait);
        cacheWaitSamples++;
        cacheWaitVector.record(wait);
        if (pathEdge >= 0 && pathEdge < (int)edgeTotalCacheWait.size()) {
            edgeTotalCacheWait[pathEdge] += wait;
            edgeMaxCacheWait[pathEdge] = std::max(edgeMaxCacheWait[pathEdge], wait);
            edgeCacheWaitSamples[pathEdge]++;
        }
    }

    for (int cachedEdge : state.cachedEdges) {
        controllerCacheBytes[cachedEdge] = std::max(0L, controllerCacheBytes[cachedEdge] - state.keyBytes);
        currentControllerCacheBytesTotal = std::max(0L, currentControllerCacheBytesTotal - state.keyBytes);
        sendCacheCommand(cachedEdge, state, true);
    }

    activeTasks.erase(it);
    finishWorkingTraceRunIfDone();
}

std::vector<std::vector<int>> QKDNC::findAllShortestPaths(int srcId, int dstId) const
{
    if (srcId < 0 || dstId < 0 || srcId >= (int)adjacency.size() || dstId >= (int)adjacency.size())
        return {};

    std::vector<int> dist(adjacency.size(), std::numeric_limits<int>::max());
    std::queue<int> q;
    dist[srcId] = 0;
    q.push(srcId);

    while (!q.empty()) {
        int node = q.front();
        q.pop();
        for (const auto& next : adjacency[node]) {
            if (dist[next.first] == std::numeric_limits<int>::max()) {
                dist[next.first] = dist[node] + 1;
                q.push(next.first);
            }
        }
    }

    std::vector<std::vector<int>> paths;
    if (dist[dstId] == std::numeric_limits<int>::max())
        return paths;

    std::vector<int> current;
    std::function<void(int)> dfs = [&](int node) {
        if (node == dstId) {
            paths.push_back(current);
            return;
        }
        for (const auto& next : adjacency[node]) {
            int nextNode = next.first;
            int edgeIndex = next.second;
            if (dist[nextNode] == dist[node] + 1) {
                current.push_back(edgeIndex);
                dfs(nextNode);
                current.pop_back();
            }
        }
    };

    dfs(srcId);
    return paths;
}

std::vector<int> QKDNC::choosePath(const std::vector<std::vector<int>>& candidates, int keyBytes)
{
    if (candidates.size() == 1)
        return candidates.front();

    if (pathSelection == "roundRobin") {
        const auto& selected = candidates[roundRobinCounter % candidates.size()];
        roundRobinCounter++;
        return selected;
    }

    int bestIndex = 0;
    simtime_t bestFinish = SimTime::getMaxTime();
    int bestQueueSum = std::numeric_limits<int>::max();
    long bestMaxCache = std::numeric_limits<long>::max();

    for (int i = 0; i < (int)candidates.size(); ++i) {
        simtime_t candidateFinish = SIMTIME_ZERO;
        int queueSum = 0;
        long maxCache = 0;
        for (int edgeIndex : candidates[i]) {
            candidateFinish = std::max(candidateFinish, projectedEdgeFinish(edgeIndex, keyBytes));
            queueSum += estimatedQueueDepth[edgeIndex];
            maxCache = std::max(maxCache, controllerCacheBytes[edgeIndex]);
        }

        if (candidateFinish < bestFinish ||
                (candidateFinish == bestFinish && queueSum < bestQueueSum) ||
                (candidateFinish == bestFinish && queueSum == bestQueueSum && maxCache < bestMaxCache)) {
            bestIndex = i;
            bestFinish = candidateFinish;
            bestQueueSum = queueSum;
            bestMaxCache = maxCache;
        }
    }

    return candidates[bestIndex];
}

simtime_t QKDNC::projectedEdgeFinish(int edgeIndex, int keyBytes) const
{
    double productionSeconds = keyBytes * 8.0 / bitRateBps;
    return std::max(edgeAvailableTime[edgeIndex], simTime()) + productionSeconds;
}

void QKDNC::sendCacheCommand(int edgeIndex, const TaskState& state, bool release)
{
    // Cache accounting is centralized in this abstract graph model.
}

int QKDNC::randomDifferentNode(int srcId)
{
    int dstId = srcId;
    while (dstId == srcId)
        dstId = nodeIds[intuniform(0, (int)nodeIds.size() - 1)];
    return dstId;
}

bool QKDNC::isKnownNode(int nodeId) const
{
    return std::find(nodeIds.begin(), nodeIds.end(), nodeId) != nodeIds.end();
}

const NodeInfo *QKDNC::findNode(int nodeId) const
{
    for (const auto& node : nodes) {
        if (node.nodeId == nodeId)
            return &node;
    }
    return nullptr;
}

int QKDNC::otherEndpoint(int edgeIndex, int nodeId) const
{
    if (edgeIndex < 0 || edgeIndex >= (int)edges.size())
        return -1;
    const EdgeInfo& edge = edges[edgeIndex];
    if (edge.srcId == nodeId)
        return edge.dstId;
    if (edge.dstId == nodeId)
        return edge.srcId;
    return -1;
}

std::string QKDNC::nodeLabel(int nodeId) const
{
    const NodeInfo *node = findNode(nodeId);
    if (node == nullptr)
        return std::to_string(nodeId);
    return node->name + "(" + std::to_string(nodeId) + ")";
}

std::string QKDNC::formatPathNodes(const std::vector<int>& pathEdges, int srcId) const
{
    std::stringstream out;
    int current = srcId;
    out << nodeLabel(current);
    for (int edgeIndex : pathEdges) {
        int next = otherEndpoint(edgeIndex, current);
        if (next < 0) {
            out << " -> ?";
            break;
        }
        out << " -> " << nodeLabel(next);
        current = next;
    }
    return out.str();
}

std::string QKDNC::formatPathEdges(const std::vector<int>& pathEdges) const
{
    std::stringstream out;
    for (int i = 0; i < (int)pathEdges.size(); ++i) {
        if (i != 0)
            out << ",";
        int edgeIndex = pathEdges[i];
        out << edges[edgeIndex].edgeId;
    }
    return out.str();
}

std::string QKDNC::formatEdgeQueue(int edgeIndex) const
{
    if (edgeIndex < 0 || edgeIndex >= (int)edgeTaskQueues.size())
        return "[]";

    std::stringstream out;
    out << "[";
    const auto& queue = edgeTaskQueues[edgeIndex];
    for (int i = 0; i < (int)queue.size(); ++i) {
        if (i != 0)
            out << ", ";
        const EdgeQueueEntry& entry = queue[i];
        out << "taskId=" << entry.taskId
            << "(" << nodeLabel(entry.srcId) << "->" << nodeLabel(entry.dstId)
            << ", " << entry.startTime << "-" << entry.finishTime << ")";
    }
    out << "]";
    return out.str();
}

} // namespace qkdn_centr_sim
