#!/usr/bin/env python3
import argparse
from _pytest import outcomes
import pytest
import time
from collections import defaultdict


def transform_input(input_):
    counts = defaultdict(lambda:0)
    for value in input_.splitlines():
        counts[int(value)] += 1
    return counts


def read_input(file_name):
    with open(file_name, "r") as f:
        return f.read()


def solve_part1(input_):
    counts = transform_input(input_)
    entries = sorted(counts.items(), key=lambda x:x[1], reverse=True)

    output = 1
    for key, _ in entries[:3]:
        output *= key
    return output




def solve_part2(input_):
    counts = transform_input(input_)
    entries = sorted(counts.items(), key=lambda x:x[1])

    output = 1
    for key, _ in entries[:3]:
        output *= key
    return output


def parse_args():
    parser = argparse.ArgumentParser(description="Solution to 2026 day 1")
    parser.add_argument(
        "file_name",
        type=str,
        default="year2026/day1/data/input.txt",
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
    "input1, output1", [("year2026/day1/data/test_input0.txt", 186276)]
)
def testPart1(input1, output1):
    assert solve_part1(read_input(input1)) == output1


@pytest.mark.parametrize(
    "input2, output2", [("year2026/day1/data/test_input0.txt", 193050)]
)
def testPart2(input2, output2):
    assert solve_part2(read_input(input2)) == output2
