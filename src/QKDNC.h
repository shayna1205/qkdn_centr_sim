#ifndef __QKDN_CENTR_SIM_QKDNC_H
#define __QKDN_CENTR_SIM_QKDNC_H

#include <omnetpp.h>

#include <map>
#include <set>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace qkdn_centr_sim {

struct EdgeInfo {
    int edgeId;
    int srcId;
    int dstId;
};

struct NodeInfo {
    int nodeId;
    std::string name;
    double latitude = 0;
    double longitude = 0;
};

struct TaskState {
    int taskId = -1;
    int userId = -1;
    int srcId = -1;
    int dstId = -1;
    int keyBytes = 0;
    omnetpp::simtime_t requestTime;
    std::vector<int> pathEdges;
    std::set<int> completedEdges;
    std::set<int> cachedEdges;
    std::map<int, omnetpp::simtime_t> edgeStartTime;
    std::map<int, omnetpp::simtime_t> edgeFinishTime;
};

struct EdgeQueueEntry {
    int taskId = -1;
    int srcId = -1;
    int dstId = -1;
    omnetpp::simtime_t startTime;
    omnetpp::simtime_t finishTime;
};

struct WorkingTraceEntry {
    int traceIndex = -1;
    int userId = -1;
    int srcId = -1;
    int dstId = -1;
    int keyBytes = 0;
    omnetpp::simtime_t arrivalTime;
};

class QKDNC : public omnetpp::cSimpleModule
{
  private:
    enum SelfKind {
        FIXED_PAIR_EVENT_BASE = 1000,
        RANDOM_PAIR_EVENT = 9000,
        WORKING_TRACE_EVENT = 9500,
        EDGE_START_EVENT_BASE = 10000
    };

    std::vector<EdgeInfo> edges;
    std::vector<NodeInfo> nodes;
    std::vector<int> nodeIds;
    std::unordered_map<int, int> nodeGateIndexById;
    std::vector<std::vector<std::pair<int, int>>> adjacency;
    std::vector<omnetpp::simtime_t> edgeAvailableTime;
    std::vector<int> estimatedQueueDepth;
    std::vector<int> activeEdgeSubtasks;
    std::vector<std::vector<EdgeQueueEntry>> edgeTaskQueues;
    std::vector<std::vector<omnetpp::cChannel *>> edgeDisplayChannels;
    std::vector<long> controllerCacheBytes;
    std::vector<long> maxControllerCacheBytesByEdge;
    std::vector<long> edgeUseCount;
    std::unordered_map<int, int> activeSubtasksBySenderNodeId;
    std::vector<std::pair<int, int>> fixedPairs;
    std::vector<double> randomInterArrivalOptions;
    std::vector<WorkingTraceEntry> workingTrace;
    std::unordered_map<int, TaskState> activeTasks;

    std::string requestMode;
    std::string pathSelection;
    double bitRateBps = 8000.0;
    double trafficEndTime = 1800.0;
    int nextTaskId = 0;
    long generatedTasks = 0;
    long completedTasks = 0;
    long droppedTasks = 0;
    long roundRobinCounter = 0;
    int nextWorkingTraceIndex = 0;
    double totalDelay = 0.0;
    double maxDelay = 0.0;
    double totalTaskWorkingDuration = 0.0;
    double maxTaskWorkingDuration = 0.0;
    double totalCacheWait = 0.0;
    double maxCacheWait = 0.0;
    std::vector<double> edgeTotalCacheWait;
    std::vector<double> edgeMaxCacheWait;
    std::vector<long> edgeCacheWaitSamples;
    long currentControllerCacheBytesTotal = 0;
    long maxControllerCacheBytesTotal = 0;
    long maxControllerCacheBytesOnSingleEdge = 0;
    long cacheWaitSamples = 0;

    omnetpp::cOutVector taskDelayVector;
    omnetpp::cOutVector taskWorkingDurationVector;
    omnetpp::cOutVector taskHopCountVector;
    omnetpp::cOutVector cacheWaitVector;

  protected:
    virtual void initialize() override;
    virtual void handleMessage(omnetpp::cMessage *msg) override;
    virtual void finish() override;

  private:
    void initTopology();
    void loadNodes(const std::string& path);
    void loadEdges(const std::string& path);
    void drawTopologyOnCanvas();
    omnetpp::cFigure::Point mapNodeToCanvas(const NodeInfo& node, double minLat, double maxLat, double minLon, double maxLon) const;
    void placeNodeModules(double minLat, double maxLat, double minLon, double maxLon);
    void resolveEdgeDisplayChannels();
    void collectEdgeDisplayChannels(int edgeIndex, omnetpp::cModule *from, omnetpp::cModule *to);
    void scheduleEdgeStart(int edgeIndex, omnetpp::simtime_t startTime);
    void handleEdgeStart(int edgeIndex);
    void setEdgeBusyVisual(int edgeIndex, bool busy);
    void parseFixedPairs();
    void parseRandomIntervals();
    void scheduleInitialRequests();
    void scheduleFixedRequestAt(int pairIndex, omnetpp::simtime_t arrivalTime);
    void scheduleNextFixedRequest(int pairIndex);
    void scheduleNextRandomRequest();
    std::string workingTracePath() const;
    bool loadWorkingTrace();
    void generateWorkingTrace();
    void saveWorkingTrace() const;
    void scheduleNextWorkingTraceEntry();
    void finishWorkingTraceRunIfDone();
    void processRequest(int userId, int srcId, int dstId, int keyBytes);
    void handleCompletion(class LinkCompletion *completion);
    std::vector<std::vector<int>> findAllShortestPaths(int srcId, int dstId) const;
    std::vector<int> choosePath(const std::vector<std::vector<int>>& candidates, int keyBytes);
    omnetpp::simtime_t projectedEdgeFinish(int edgeIndex, int keyBytes) const;
    void sendCacheCommand(int edgeIndex, const TaskState& state, bool release);
    int randomDifferentNode(int srcId);
    bool isKnownNode(int nodeId) const;
    const NodeInfo *findNode(int nodeId) const;
    int otherEndpoint(int edgeIndex, int nodeId) const;
    std::string nodeLabel(int nodeId) const;
    std::string formatPathNodes(const std::vector<int>& pathEdges, int srcId) const;
    std::string formatPathEdges(const std::vector<int>& pathEdges) const;
    std::string formatEdgeQueue(int edgeIndex) const;
};

} // namespace qkdn_centr_sim

#endif
