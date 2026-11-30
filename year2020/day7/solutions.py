#!/usr/bin/env python3
import argparse
import re
import pytest
import time

from collections import defaultdict, deque


def transform_input(input_):

    parents = defaultdict(list)
    connections = defaultdict(list)

    for line in input_.splitlines():
        bag, contents = line.split("s contain ")
        for val, content in re.findall(r"(\d+) ([a-z]+ [a-z]+ bag)", contents):
            connections[bag].append([int(val), content])
            parents[content].append(bag)

    return parents, connections


def read_input(file_name):
    with open(file_name, "r") as f:
        return f.read()


def solve_part1(input_):
    parents, _ = transform_input(input_)

    visited = set()
    q = deque(["shiny gold bag"])
    while q:
        bag = q.popleft()

        if bag not in parents:
            continue

        for parent in parents[bag]:
            q.append(parent)
            visited.add(parent)

    return len(visited)


def get_number_of_bags(bag, connections):
    if bag not in connections:
        return 1

    out = 1
    for val, child in connections[bag]:
        out += val * get_number_of_bags(child, connections)

    return out


def solve_part2(input_):
    _, connections = transform_input(input_)

    return get_number_of_bags("shiny gold bag", connections) - 1


def parse_args():
    parser = argparse.ArgumentParser(description="Solution to 2020 day 7")
    parser.add_argument(
        "file_name",
        type=str,
        default="year2020/day7/data/input.txt",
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
    "input1, output1", [("year2020/day7/data/test_input0.txt", 4)]
)
def testPart1(input1, output1):
    assert solve_part1(read_input(input1)) == output1


@pytest.mark.parametrize(
    "input2, output2",
    [
        ("year2020/day7/data/test_input0.txt", 32),
        ("year2020/day7/data/test_input1.txt", 126),
    ],
)
def testPart2(input2, output2):
    assert solve_part2(read_input(input2)) == output2
