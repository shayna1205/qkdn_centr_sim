#include "QkdnNode.h"

#include "QkdnMessages_m.h"

#include <algorithm>

using namespace omnetpp;

namespace qkdn_centr_sim {

Define_Module(QkdnNode);

void QkdnNode::initialize()
{
    nodeIndex = par("nodeIndex");
}

void QkdnNode::handleMessage(cMessage *msg)
{
    auto *task = dynamic_cast<LinkTask *>(msg);
    if (task != nullptr) {
        if (task->isSelfMessage()) {
            if (task->getKind() == NODE_TASK_START) {
                queuedSubtasks = std::max(0L, queuedSubtasks - 1);
                startTask(task);
                return;
            }

            if (task->getKind() == NODE_TASK_FINISH) {
                finishTask(task);
                delete task;
                return;
            }

            delete task;
            return;
        }

        receivedSubtasks++;
        if (task->getProductionStart() > simTime()) {
            queuedSubtasks++;
            EV_INFO << "[Node " << task->getSrcId()
                    << "] t=" << simTime()
                    << " queued subtask taskId=" << task->getTaskId()
                    << ", edge=" << task->getEdgeId()
                    << ", dstNode=" << task->getDstId()
                    << ", queuedSubtasks=" << queuedSubtasks
                    << ", plannedStart=" << task->getProductionStart()
                    << ", plannedFinish=" << task->getProductionFinish()
                    << "\n";
            task->setKind(NODE_TASK_START);
            task->setSchedulingPriority(1);
            scheduleAt(task->getProductionStart(), task);
        }
        else {
            startTask(task);
        }
        return;
    }

    delete msg;
}

void QkdnNode::startTask(LinkTask *task)
{
    activeSubtasks++;
    maxActiveSubtasks = std::max(maxActiveSubtasks, activeSubtasks);
    EV_INFO << "[Node " << task->getSrcId()
            << "] t=" << simTime()
            << " start subtask taskId=" << task->getTaskId()
            << ", edge=" << task->getEdgeId()
            << ", dstNode=" << task->getDstId()
            << ", activeSubtasks=" << activeSubtasks
            << ", queuedSubtasks=" << queuedSubtasks
            << ", plannedFinish=" << task->getProductionFinish()
            << "\n";
    task->setKind(NODE_TASK_FINISH);
    task->setSchedulingPriority(-1);
    scheduleAt(task->getProductionFinish(), task);
}

void QkdnNode::finishTask(LinkTask *task)
{
    activeSubtasks = std::max(0L, activeSubtasks - 1);
    completedSubtasks++;
    EV_INFO << "[Node " << task->getSrcId()
            << "] t=" << simTime()
            << " finish subtask taskId=" << task->getTaskId()
            << ", edge=" << task->getEdgeId()
            << ", dstNode=" << task->getDstId()
            << ", activeSubtasksNow=" << activeSubtasks
            << ", completedSubtasks=" << completedSubtasks
            << "\n";

    auto *completion = new LinkCompletion("linkCompletionReport");
    completion->setTaskId(task->getTaskId());
    completion->setUserId(task->getUserId());
    completion->setEdgeIndex(task->getEdgeIndex());
    completion->setEdgeId(task->getEdgeId());
    completion->setSrcId(task->getSrcId());
    completion->setDstId(task->getDstId());
    completion->setKeyBytes(task->getKeyBytes());
    completion->setRequestTime(task->getRequestTime());
    completion->setProductionStart(task->getProductionStart());
    completion->setProductionFinish(task->getProductionFinish());

    cModule *controller = getParentModule()->getSubmodule("controller");
    if (controller == nullptr)
        throw cRuntimeError("Cannot report completion: missing controller module");

    EV_INFO << "[Node " << task->getSrcId()
            << "] t=" << simTime()
            << " report completion taskId=" << task->getTaskId()
            << ", edge=" << task->getEdgeId()
            << ", dstNode=" << task->getDstId()
            << "\n";
    sendDirect(completion, controller, "reportIn");
}

void QkdnNode::finish()
{
    recordScalar("receivedSubtasks", receivedSubtasks);
    recordScalar("queuedSubtasksAtEnd", queuedSubtasks);
    recordScalar("activeSubtasksAtEnd", activeSubtasks);
    recordScalar("completedSubtasks", completedSubtasks);
    recordScalar("maxActiveSubtasks", maxActiveSubtasks);
}

} // namespace qkdn_centr_sim
