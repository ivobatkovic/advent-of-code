#!/usr/bin/env python3
import argparse
import heapq
import re
import pytest
import time

from collections import defaultdict


def transform_input(input_):

    connections = defaultdict(list)
    deps = defaultdict(list)

    for line in input_.splitlines():
        src, dst = re.findall(r" ([A-Z]) ", line)
        connections[src].append(dst)
        deps[dst].append(src)
    return connections, deps


def read_input(file_name):
    with open(file_name, "r") as f:
        return f.read()


def solve_part1(input_):
    connections, deps = transform_input(input_)

    q = []
    for parent in connections.keys():
        if parent not in deps:
            heapq.heappush(q, parent)

    output = ""
    visited = set()

    while q:
        node = heapq.heappop(q)

        visited.add(node)
        output += node

        for child in connections[node]:
            if all([child in visited for child in deps[child]]):
                heapq.heappush(q, child)

    return output


def solve_part2(input_, workers=5, base=60):
    connections, deps = transform_input(input_)

    available = []
    for node in connections:
        if node not in deps:
            heapq.heappush(available, node)

    running = []
    current_time = 0
    visited = set()

    while available or running:
        while available and len(running) < workers:
            node = heapq.heappop(available)
            duration = base + ord(node) - ord("A") + 1
            heapq.heappush(running, (current_time + duration, node))

        finished_time, finished_node = heapq.heappop(running)
        current_time = finished_time
        visited.add(finished_node)

        for child in connections[finished_node]:
            if (
                all(parent in visited for parent in deps[child])
                and child not in visited
                and child not in available
            ):
                heapq.heappush(available, child)

    return current_time


def parse_args():
    parser = argparse.ArgumentParser(description="Solution to 2018 day 7")
    parser.add_argument(
        "file_name",
        type=str,
        default="year2018/day7/data/input.txt",
        nargs="?",
        help="Path to data file",
    )
    return parser.parse_args()


def main():
    parser = parse_args()
    input_ = read_input(parser.file_name)

    t0 = time.time()
    part1 = solve_part1(input_)
    time_part1 = round((time.time() - t0) * 1e3)
    print(f"Solution to part one: {part1} (time taken {time_part1:.2f}[ms])")

    t0 = time.time()
    part2 = solve_part2(input_)
    time_part2 = round((time.time() - t0) * 1e3)
    print(f"Solution to part two: {part2} (time taken {time_part2:.2f}[ms])")


if __name__ == "__main__":
    main()


@pytest.mark.parametrize(
    "input1, output1", [("year2018/day7/data/test_input0.txt", "CABDFE")]
)
def testPart1(input1, output1):
    assert solve_part1(read_input(input1)) == output1


@pytest.mark.parametrize(
    "input2, output2", [("year2018/day7/data/test_input0.txt", 15)]
)
def testPart2(input2, output2):
    assert solve_part2(read_input(input2), workers=2, base=0) == output2
