#!/usr/bin/env python3
import argparse
import pytest
import time

from collections import defaultdict


def transform_input(input_):
    count = defaultdict(int)
    for x in list(map(int,input_.split(","))):
        count[x] += 1
    return count


def read_input(file_name):
    with open(file_name, "r") as f:
        return f.read()


def compute(pos, count, part_two = False):
    fuel = 0
    for key, value in count.items():
        offset = abs(pos-key)
        fuel += value * offset * (offset + 1) // 2 if part_two else value * offset
    return fuel


def solve_part1(input_):
    count = transform_input(input_)
    max_pos = max(pos for pos in count.keys())
    return min(compute(i,count) for i in range(max_pos))


def solve_part2(input_):
    count = transform_input(input_)
    max_pos = max(pos for pos in count.keys())
    return min(compute(i,count,part_two=True) for i in range(max_pos))


def parse_args():
    parser = argparse.ArgumentParser(description="Solution to 2021 day 7")
    parser.add_argument(
        "file_name",
        type=str,
        default="year2021/day7/data/input.txt",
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
    "input1, output1", [("year2021/day7/data/test_input0.txt", 37)]
)
def testPart1(input1, output1):
    assert solve_part1(read_input(input1)) == output1


@pytest.mark.parametrize(
    "input2, output2", [("year2021/day7/data/test_input0.txt", 168)]
)
def testPart2(input2, output2):
    assert solve_part2(read_input(input2)) == output2
