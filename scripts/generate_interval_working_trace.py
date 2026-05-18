#!/usr/bin/env python3
import argparse
import csv
import random
from pathlib import Path


def parse_node_ids(text):
    if "-" in text and " " not in text and "," not in text:
        start_text, end_text = text.split("-", 1)
        start = int(start_text)
        end = int(end_text)
        if end < start:
            raise ValueError("node id range end must be >= start")
        return list(range(start, end + 1))
    return [int(item) for item in text.replace(",", " ").split()]


def interval_label(value):
    return f"{value:g}"


def make_row(trace_index, arrival, src, dst, key_bytes):
    return {
        "traceIndex": trace_index,
        "arrivalTime": f"{arrival:.12g}",
        "srcId": src,
        "dstId": dst,
        "keyBytes": key_bytes,
        "userId": 0,
    }


def generate_trace(node_ids, count, key_bytes, first_arrival, interval, seed):
    if len(node_ids) < 2:
        raise ValueError("at least two node ids are required")
    if count <= 0:
        raise ValueError("count must be positive")
    if interval <= 0:
        raise ValueError("interval must be positive")

    rng = random.Random(seed)
    arrival = first_arrival
    rows = []
    for trace_index in range(count):
        src = rng.choice(node_ids)
        dst = rng.choice(node_ids)
        while dst == src:
            dst = rng.choice(node_ids)
        rows.append(make_row(trace_index, arrival, src, dst, key_bytes))
        arrival += interval
    return rows


def write_trace(path, rows):
    path.parent.mkdir(parents=True, exist_ok=True)
    with path.open("w", newline="", encoding="utf-8") as f:
        writer = csv.DictWriter(
            f,
            fieldnames=["traceIndex", "arrivalTime", "srcId", "dstId", "keyBytes", "userId"],
        )
        writer.writeheader()
        writer.writerows(rows)


def main():
    parser = argparse.ArgumentParser(description="Generate interval-based random workingTrace CSV files.")
    parser.add_argument("--seed", type=int, required=True)
    parser.add_argument("--interval", type=float, action="append", default=None,
                        help="Fixed inter-arrival interval in seconds. Can be repeated.")
    parser.add_argument("--intervals", default="0.5 1 3 5 10",
                        help="Whitespace/comma separated intervals used when --interval is omitted.")
    parser.add_argument("--nodes", default="1-37")
    parser.add_argument("--count", type=int, default=600)
    parser.add_argument("--key-bytes", type=int, default=10000)
    parser.add_argument("--first-arrival", type=float, default=1.0)
    parser.add_argument("--output-dir", default="data")
    args = parser.parse_args()

    intervals = args.interval
    if intervals is None:
        intervals = [float(item) for item in args.intervals.replace(",", " ").split()]

    node_ids = parse_node_ids(args.nodes)
    output_dir = Path(args.output_dir)
    for interval in intervals:
        rows = generate_trace(
            node_ids=node_ids,
            count=args.count,
            key_bytes=args.key_bytes,
            first_arrival=args.first_arrival,
            interval=interval,
            seed=args.seed,
        )
        output = output_dir / f"workingTrace-interval{interval_label(interval)}-seed{args.seed}.csv"
        write_trace(output, rows)
        print(f"Wrote {len(rows)} tasks to {output}")


if __name__ == "__main__":
    main()
