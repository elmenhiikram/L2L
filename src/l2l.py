import xml.etree.ElementTree as ET
import csv

# Charger le fichier XML
tree = ET.parse("l2l-flow.xml")
root = tree.getroot()

# Liste pour stocker les lignes CSV
csv_data = []

# En-têtes CSV
headers = [
    "FlowId", "SourceAddress", "DestinationAddress", "Protocol",
    "SourcePort", "DestinationPort", "TxPackets", "RxPackets", "LostPackets",
    "TxBytes", "RxBytes", "DelaySum (s)", "JitterSum (s)", "LastDelay (s)", "TimesForwarded"
]

# Extraire les infos depuis FlowMonitor
flow_stats = root.find("FlowStats")
classifier = root.find("Ipv4FlowClassifier")

# Dictionnaire de correspondance FlowId → (src, dst, protocol, ports)
flow_map = {}
for flow in classifier.findall("Flow"):
    flow_id = flow.get("flowId")
    src = flow.get("sourceAddress")
    dst = flow.get("destinationAddress")
    proto = flow.get("protocol")
    sport = flow.get("sourcePort")
    dport = flow.get("destinationPort")
    flow_map[flow_id] = (src, dst, proto, sport, dport)

# Remplir les données
for flow in flow_stats.findall("Flow"):
    fid = flow.get("flowId")
    txp = flow.get("txPackets")
    rxp = flow.get("rxPackets")
    lost = flow.get("lostPackets")
    txb = flow.get("txBytes")
    rxb = flow.get("rxBytes")
    delay = float(flow.get("delaySum").replace("+", "").replace("ns", "")) / 1e9
    jitter = float(flow.get("jitterSum").replace("+", "").replace("ns", "")) / 1e9
    last_delay = float(flow.get("lastDelay").replace("+", "").replace("ns", "")) / 1e9
    forwarded = flow.get("timesForwarded")

    # Infos d'adressage
    if fid in flow_map:
        src, dst, proto, sport, dport = flow_map[fid]
    else:
        src = dst = proto = sport = dport = "N/A"

    csv_data.append([
        fid, src, dst, proto, sport, dport, txp, rxp, lost,
        txb, rxb, round(delay, 6), round(jitter, 6), round(last_delay, 6), forwarded
    ])

# Écriture dans un fichier CSV
with open("l2l.csv", "w", newline="") as f:
    writer = csv.writer(f)
    writer.writerow(headers)
    writer.writerows(csv_data)

print("✅ Fichier CSV généré : l2l.csv")
