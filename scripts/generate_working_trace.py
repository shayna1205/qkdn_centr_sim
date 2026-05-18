#!/usr/bin/env python3
import argparse
import csv
import random
from pathlib import Path


def parse_pairs(text):
    pairs = []
    for index, token in enumerate(text.split()):
        left, sep, right = token.partition("-")
        if not sep:
            raise ValueError(f"Invalid pair '{token}', expected src-dst")
        src = int(left)
        dst = int(right)
        if src == dst:
            raise ValueError(f"Invalid pair '{token}', src and dst are identical")
        pairs.append((index, src, dst))
    if not pairs:
        raise ValueError("At least one fixed pair is required")
    return pairs


def parse_node_ids(text):
    if "-" in text and " " not in text and "," not in text:
        left, right = text.split("-", 1)
        start = int(left)
        end = int(right)
        if end < start:
            raise ValueError("node id range end must be >= start")
        return list(range(start, end + 1))
    return [int(item) for item in text.replace(",", " ").split()]


def generate_fix_trace(pairs, count, key_bytes, first_arrival, min_interval, max_interval, seed):
    if min_interval <= 0 or max_interval < min_interval:
        raise ValueError("invalid fixed interval range")

    rng = random.Random(seed)
    next_arrivals = []
    for pair_index, src, dst in pairs:
        arrival = first_arrival
        if pair_index > 0:
            arrival += rng.uniform(0, min_interval)
        next_arrivals.append([arrival, pair_index, src, dst])

    rows = []
    for trace_index in range(count):
        arrival, user_id, src, dst = min(next_arrivals, key=lambda item: (item[0], item[1]))
        rows.append(make_row(trace_index, arrival, src, dst, key_bytes, user_id))
        next_arrivals[user_id][0] += rng.uniform(min_interval, max_interval)
    return rows


def generate_random_trace(node_ids, count, key_bytes, first_arrival, interval_options, seed):
    if len(node_ids) < 2:
        raise ValueError("random trace requires at least two node ids")
    if not interval_options:
        raise ValueError("random trace requires at least one interval option")

    rng = random.Random(seed)
    arrival = first_arrival
    rows = []
    for trace_index in range(count):
        src = rng.choice(node_ids)
        dst = rng.choice(node_ids)
        while dst == src:
            dst = rng.choice(node_ids)
        rows.append(make_row(trace_index, arrival, src, dst, key_bytes, 0))
        arrival += rng.choice(interval_options)
    return rows


def make_row(trace_index, arrival, src, dst, key_bytes, user_id):
    return {
        "traceIndex": trace_index,
        "arrivalTime": f"{arrival:.12g}",
        "srcId": src,
        "dstId": dst,
        "keyBytes": key_bytes,
        "userId": user_id,
    }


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
    parser = argparse.ArgumentParser(description="Generate QKDN workingTrace CSV files.")
    parser.add_argument("--mode", choices=["fix", "random"], required=True)
    parser.add_argument("--seed", type=int, required=True, help="Seed set used by the simulation run.")
    parser.add_argument("--output", default=None, help="Output CSV path. Defaults to data/workingTrace-<mode>-seed<seed>.csv.")
    parser.add_argument("--pairs", default="1-21 1-14 1-10 1-25 1-35 1-22")
    parser.add_argument("--nodes", default="1-37")
    parser.add_argument("--count", type=int, default=600)
    parser.add_argument("--key-bytes", type=int, default=10000)
    parser.add_argument("--first-arrival", type=float, default=1.0)
    parser.add_argument("--fix-min-interval", type=float, default=30.0)
    parser.add_argument("--fix-max-interval", type=float, default=180.0)
    parser.add_argument("--random-intervals", default="3 6 10")
    args = parser.parse_args()

    if args.count <= 0:
        raise ValueError("count must be positive")

    if args.mode == "fix":
        rows = generate_fix_trace(
            pairs=parse_pairs(args.pairs),
            count=args.count,
            key_bytes=args.key_bytes,
            first_arrival=args.first_arrival,
            min_interval=args.fix_min_interval,
            max_interval=args.fix_max_interval,
            seed=args.seed,
        )
    else:
        intervals = [float(item) for item in args.random_intervals.replace(",", " ").split()]
        rows = generate_random_trace(
            node_ids=parse_node_ids(args.nodes),
            count=args.count,
            key_bytes=args.key_bytes,
            first_arrival=args.first_arrival,
            interval_options=intervals,
            seed=args.seed,
        )

    output = Path(args.output) if args.output else Path("data") / f"workingTrace-{args.mode}-seed{args.seed}.csv"
    write_trace(output, rows)
    print(f"Wrote {len(rows)} {args.mode} tasks to {output}")


if __name__ == "__main__":
    main()
