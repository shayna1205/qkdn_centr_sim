#ifndef __QKDN_CENTR_SIM_QKDNNODE_H
#define __QKDN_CENTR_SIM_QKDNNODE_H

#include <omnetpp.h>

namespace qkdn_centr_sim {

class QkdnNode : public omnetpp::cSimpleModule
{
  private:
    enum NodeTaskKind {
        NODE_TASK_START = 2001,
        NODE_TASK_FINISH = 2002
    };

    int nodeIndex = -1;
    long receivedSubtasks = 0;
    long queuedSubtasks = 0;
    long activeSubtasks = 0;
    long completedSubtasks = 0;
    long maxActiveSubtasks = 0;

    void startTask(class LinkTask *task);
    void finishTask(class LinkTask *task);

  protected:
    virtual void initialize() override;
    virtual void handleMessage(omnetpp::cMessage *msg) override;
    virtual void finish() override;
};

} // namespace qkdn_centr_sim

#endif
