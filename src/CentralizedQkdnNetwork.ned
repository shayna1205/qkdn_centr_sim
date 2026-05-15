package src;

simple QKDNC
{
    parameters:
        @class(qkdn_centr_sim::QKDNC);
        string edgeFile = default("D:/omnetppprojects/38edges.txt");
        string nodeFile = default("D:/omnetppprojects/37nodes.xlsx");
        string requestMode = default("fixedPairs");       // fixedPairs or randomPairs
        string pathSelection = default("roundRobin");     // busyAware or roundRobin
        string fixedPairs = default("1-21 1-14 1-10 1-25 1-35 1-22");
        double fixedFirstArrival @unit(s) = default(1s);
        double fixedInitialPairSpacing @unit(s) = default(1s);
        volatile double fixedInterArrivalMin @unit(s) = default(30s);
        volatile double fixedInterArrivalMax @unit(s) = default(180s);
        int fixedKeyBytes = default(10000);
        int workingTraceTaskCount = default(600);
        string workingTraceFile = default("");
        string randomInterArrivalOptions = default("10 30 60");
        int randomMinKeyBytes = default(1024);
        int randomMaxKeyBytes = default(10240);
        double trafficEndTime @unit(s) = default(1800s);
        double bitRateBps @unit(bps) = default(8000bps);
        @display("i=block/control");
    gates:
        input reportIn;
}

simple QkdnNode
{
    parameters:
        @class(qkdn_centr_sim::QkdnNode);
        int nodeIndex;
        @display("i=device/router");
    gates:
        input controllerIn;
        inout link[];
}

network CentralizedQkdnNetwork
{
    parameters:
        int numNodes = default(37);
        double bitRateBps @unit(bps) = default(8000bps);
        @display("bgb=1500,860");
    types:
        channel Link extends ned.DatarateChannel {
            datarate = 8kbps;
            @display("ls=#708090,1;t=8kbps");
        }
    submodules:
        controller: QKDNC {
            parameters:
                bitRateBps = parent.bitRateBps;
                @display("p=1415,70");
        }
        node[numNodes]: QkdnNode {
            parameters:
                nodeIndex = index;
            @display("p=1280,80,row,22");
        }
    connections allowunconnected:
        node[0].link++ <--> Link <--> node[1].link++;
        node[0].link++ <--> Link <--> node[5].link++;
        node[1].link++ <--> Link <--> node[4].link++;
        node[4].link++ <--> Link <--> node[3].link++;
        node[3].link++ <--> Link <--> node[2].link++;
        node[1].link++ <--> Link <--> node[6].link++;
        node[6].link++ <--> Link <--> node[7].link++;
        node[7].link++ <--> Link <--> node[8].link++;
        node[8].link++ <--> Link <--> node[24].link++;
        node[24].link++ <--> Link <--> node[27].link++;
        node[27].link++ <--> Link <--> node[34].link++;
        node[34].link++ <--> Link <--> node[35].link++;
        node[34].link++ <--> Link <--> node[36].link++;
        node[21].link++ <--> Link <--> node[23].link++;
        node[23].link++ <--> Link <--> node[22].link++;
        node[22].link++ <--> Link <--> node[26].link++;
        node[26].link++ <--> Link <--> node[25].link++;
        node[25].link++ <--> Link <--> node[24].link++;
        node[24].link++ <--> Link <--> node[13].link++;
        node[13].link++ <--> Link <--> node[14].link++;
        node[14].link++ <--> Link <--> node[15].link++;
        node[15].link++ <--> Link <--> node[28].link++;
        node[28].link++ <--> Link <--> node[29].link++;
        node[29].link++ <--> Link <--> node[20].link++;
        node[28].link++ <--> Link <--> node[30].link++;
        node[30].link++ <--> Link <--> node[31].link++;
        node[31].link++ <--> Link <--> node[32].link++;
        node[32].link++ <--> Link <--> node[33].link++;
        node[5].link++ <--> Link <--> node[9].link++;
        node[9].link++ <--> Link <--> node[16].link++;
        node[16].link++ <--> Link <--> node[13].link++;
        node[13].link++ <--> Link <--> node[19].link++;
        node[19].link++ <--> Link <--> node[18].link++;
        node[18].link++ <--> Link <--> node[17].link++;
        node[17].link++ <--> Link <--> node[20].link++;
        node[9].link++ <--> Link <--> node[10].link++;
        node[10].link++ <--> Link <--> node[11].link++;
        node[11].link++ <--> Link <--> node[12].link++;
}
