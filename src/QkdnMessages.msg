namespace qkdn_centr_sim;

message LinkTask
{
    int taskId;
    int userId;
    int edgeIndex;
    int edgeId;
    int srcId;
    int dstId;
    int keyBytes;
    simtime_t requestTime;
    simtime_t productionStart;
    simtime_t productionFinish;
}

message LinkCompletion
{
    int taskId;
    int userId;
    int edgeIndex;
    int edgeId;
    int srcId;
    int dstId;
    int keyBytes;
    simtime_t requestTime;
    simtime_t productionStart;
    simtime_t productionFinish;
}

message CacheCommand
{
    int taskId;
    int edgeIndex;
    int edgeId;
    int keyBytes;
    bool release;
}
