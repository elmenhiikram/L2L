#include "ns3/core-module.h"
#include "ns3/network-module.h"
#include "ns3/internet-module.h"
#include "ns3/csma-module.h"
#include "ns3/point-to-point-module.h"
#include "ns3/applications-module.h"
#include "ns3/netanim-module.h"
#include "ns3/flow-monitor-module.h"
#include "ns3/mobility-module.h"

using namespace ns3;

NS_LOG_COMPONENT_DEFINE("SatelliteL2LSimulation");

int main(int argc, char *argv[]) {
    CommandLine cmd;
    cmd.Parse(argc, argv);

    NodeContainer rabatPcs, rabatServer, rabatSwitch, rabatFirewall, rabatRouter;
    rabatPcs.Create(2);
    rabatServer.Create(1);
    rabatSwitch.Create(1);
    rabatFirewall.Create(1);
    rabatRouter.Create(1);

    NodeContainer casaPcs, casaServer, casaSwitch, casaFirewall, casaRouter;
    casaPcs.Create(2);
    casaServer.Create(1);
    casaSwitch.Create(1);
    casaFirewall.Create(1);
    casaRouter.Create(1);

    NodeContainer rabatLan;
    rabatLan.Add(rabatPcs);
    rabatLan.Add(rabatServer);
    rabatLan.Add(rabatSwitch);

    CsmaHelper csma;
    csma.SetChannelAttribute("DataRate", StringValue("100Mbps"));
    csma.SetChannelAttribute("Delay", StringValue("2ms"));
    NetDeviceContainer rabatLanDevices = csma.Install(rabatLan);

    PointToPointHelper p2p;
    p2p.SetDeviceAttribute("DataRate", StringValue("100Mbps"));
    p2p.SetChannelAttribute("Delay", StringValue("2ms"));
    NetDeviceContainer rabatSwFw = p2p.Install(rabatSwitch.Get(0), rabatFirewall.Get(0));
    NetDeviceContainer rabatFwRt = p2p.Install(rabatFirewall.Get(0), rabatRouter.Get(0));

    NodeContainer casaLan;
    casaLan.Add(casaPcs);
    casaLan.Add(casaServer);
    casaLan.Add(casaSwitch);
    NetDeviceContainer casaLanDevices = csma.Install(casaLan);

    NetDeviceContainer casaSwFw = p2p.Install(casaSwitch.Get(0), casaFirewall.Get(0));
    NetDeviceContainer casaFwRt = p2p.Install(casaFirewall.Get(0), casaRouter.Get(0));

    PointToPointHelper sat;
    sat.SetDeviceAttribute("DataRate", StringValue("300Mbps"));
    sat.SetChannelAttribute("Delay", StringValue("600ms"));
    NetDeviceContainer satelliteLink = sat.Install(rabatRouter.Get(0), casaRouter.Get(0));

    InternetStackHelper stack;
    stack.InstallAll();

    Ipv4AddressHelper address;
    address.SetBase("10.1.1.0", "255.255.255.0");
    Ipv4InterfaceContainer rabatLanIfs = address.Assign(rabatLanDevices);

    address.SetBase("10.1.2.0", "255.255.255.0");
    address.Assign(rabatSwFw);

    address.SetBase("10.1.3.0", "255.255.255.0");
    address.Assign(rabatFwRt);

    address.SetBase("10.2.1.0", "255.255.255.0");
    Ipv4InterfaceContainer casaLanIfs = address.Assign(casaLanDevices);

    address.SetBase("10.2.2.0", "255.255.255.0");
    address.Assign(casaSwFw);

    address.SetBase("10.2.3.0", "255.255.255.0");
    address.Assign(casaFwRt);

    address.SetBase("10.3.1.0", "255.255.255.0");
    Ipv4InterfaceContainer satIfs = address.Assign(satelliteLink);

    UdpEchoServerHelper echoServerRabat(9);
    ApplicationContainer serverRabatApp = echoServerRabat.Install(rabatServer.Get(0));
    serverRabatApp.Start(Seconds(1.0));
    serverRabatApp.Stop(Seconds(60.0));

    UdpEchoServerHelper echoServerCasa(10);
    ApplicationContainer serverCasaApp = echoServerCasa.Install(casaServer.Get(0));
    serverCasaApp.Start(Seconds(1.0));
    serverCasaApp.Stop(Seconds(60.0));

    UdpEchoClientHelper echoClientCasaToRabat(rabatLanIfs.GetAddress(2), 9);
    echoClientCasaToRabat.SetAttribute("MaxPackets", UintegerValue(100));
    echoClientCasaToRabat.SetAttribute("Interval", TimeValue(Seconds(1.0)));
    echoClientCasaToRabat.SetAttribute("PacketSize", UintegerValue(1024));
    ApplicationContainer clientCasaToRabat = echoClientCasaToRabat.Install(casaPcs.Get(0));
    clientCasaToRabat.Start(Seconds(2.0));
    clientCasaToRabat.Stop(Seconds(60.0));

    UdpEchoClientHelper echoClientRabatToCasa(casaLanIfs.GetAddress(2), 10);
    echoClientRabatToCasa.SetAttribute("MaxPackets", UintegerValue(100));
    echoClientRabatToCasa.SetAttribute("Interval", TimeValue(Seconds(1.0)));
    echoClientRabatToCasa.SetAttribute("PacketSize", UintegerValue(1024));
    ApplicationContainer clientRabatToCasa = echoClientRabatToCasa.Install(rabatPcs.Get(0));
    clientRabatToCasa.Start(Seconds(3.0));
    clientRabatToCasa.Stop(Seconds(60.0));

    // Clients supplémentaires (PC1)
    UdpEchoClientHelper echoClientCasaToRabat2(rabatLanIfs.GetAddress(2), 9);
    echoClientCasaToRabat2.SetAttribute("MaxPackets", UintegerValue(100));
    echoClientCasaToRabat2.SetAttribute("Interval", TimeValue(Seconds(0.5)));
    echoClientCasaToRabat2.SetAttribute("PacketSize", UintegerValue(512));
    ApplicationContainer clientCasaToRabat2 = echoClientCasaToRabat2.Install(casaPcs.Get(1));
    clientCasaToRabat2.Start(Seconds(5.0));
    clientCasaToRabat2.Stop(Seconds(60.0));

    UdpEchoClientHelper echoClientRabatToCasa2(casaLanIfs.GetAddress(2), 10);
    echoClientRabatToCasa2.SetAttribute("MaxPackets", UintegerValue(100));
    echoClientRabatToCasa2.SetAttribute("Interval", TimeValue(Seconds(0.5)));
    echoClientRabatToCasa2.SetAttribute("PacketSize", UintegerValue(512));
    ApplicationContainer clientRabatToCasa2 = echoClientRabatToCasa2.Install(rabatPcs.Get(1));
    clientRabatToCasa2.Start(Seconds(6.0));
    clientRabatToCasa2.Stop(Seconds(60.0));

    // Boucle pour ajouter 70 flux supplémentaires dans chaque sens
    for (int i = 0; i < 70; ++i) {
        UdpEchoClientHelper extraClientCasa(rabatLanIfs.GetAddress(2), 9);
        extraClientCasa.SetAttribute("MaxPackets", UintegerValue(1));
        extraClientCasa.SetAttribute("Interval", TimeValue(Seconds(0.5)));
        extraClientCasa.SetAttribute("PacketSize", UintegerValue(64));
        ApplicationContainer app1 = extraClientCasa.Install(casaPcs.Get(0));
        app1.Start(Seconds(10.0 + i * 0.1));
        app1.Stop(Seconds(60.0));

        UdpEchoClientHelper extraClientRabat(casaLanIfs.GetAddress(2), 10);
        extraClientRabat.SetAttribute("MaxPackets", UintegerValue(1));
        extraClientRabat.SetAttribute("Interval", TimeValue(Seconds(0.5)));
        extraClientRabat.SetAttribute("PacketSize", UintegerValue(64));
        ApplicationContainer app2 = extraClientRabat.Install(rabatPcs.Get(0));
        app2.Start(Seconds(10.0 + i * 0.1));
        app2.Stop(Seconds(60.0));
    }

    Ipv4GlobalRoutingHelper::PopulateRoutingTables();

    MobilityHelper mobility;
    mobility.SetMobilityModel("ns3::ConstantPositionMobilityModel");

    NodeContainer allNodes;
    allNodes.Add(rabatPcs);
    allNodes.Add(rabatServer);
    allNodes.Add(rabatSwitch);
    allNodes.Add(rabatFirewall);
    allNodes.Add(rabatRouter);
    allNodes.Add(casaPcs);
    allNodes.Add(casaServer);
    allNodes.Add(casaSwitch);
    allNodes.Add(casaFirewall);
    allNodes.Add(casaRouter);
    mobility.Install(allNodes);

    AnimationInterface anim("l2l.xml");
    anim.SetConstantPosition(rabatPcs.Get(0), 10, 30);
    anim.SetConstantPosition(rabatPcs.Get(1), 10, 40);
    anim.SetConstantPosition(rabatServer.Get(0), 10, 50);
    anim.SetConstantPosition(rabatSwitch.Get(0), 20, 40);
    anim.SetConstantPosition(rabatFirewall.Get(0), 30, 40);
    anim.SetConstantPosition(rabatRouter.Get(0), 40, 40);

    anim.SetConstantPosition(casaPcs.Get(0), 100, 30);
    anim.SetConstantPosition(casaPcs.Get(1), 100, 40);
    anim.SetConstantPosition(casaServer.Get(0), 100, 50);
    anim.SetConstantPosition(casaSwitch.Get(0), 90, 40);
    anim.SetConstantPosition(casaFirewall.Get(0), 80, 40);
    anim.SetConstantPosition(casaRouter.Get(0), 70, 40);

    FlowMonitorHelper flowmon;
    Ptr<FlowMonitor> monitor = flowmon.InstallAll();

    Simulator::Stop(Seconds(60.0));
    Simulator::Run();

    monitor->SerializeToXmlFile("l2l-flow.xml", true, true);
    Simulator::Destroy();

    return 0;
}
