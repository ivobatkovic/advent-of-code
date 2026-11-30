#!/usr/bin/env python3
import argparse
import re
import pytest
import time


def transform_input(input_):

    parents = {}
    values = {}

    regex = re.compile(
        r"^([a-z]+)\s+\((\d+)\)(?:\s+->\s+([a-z]+(?:,\s*[a-z]+)*))?$"
    )

    for line in input_.splitlines():
        parent, value, children_string = regex.findall(line)[0]
        values[parent] = int(value)

        children = children_string.split(", ") if children_string else []
        if children:
            parents[parent] = children

    return parents, values


def read_input(file_name):
    with open(file_name, "r") as f:
        return f.read()


def find_top(parents):

    children = set()

    for c in parents.values():
        children.update(c)

    for parent in parents:
        if parent not in children:
            return parent


def solve_part1(input_):
    parents, _ = transform_input(input_)

    return find_top(parents)


def compute_value(node, mapping, values):
    output = values[node]
    if node in mapping:
        output += sum(
            compute_value(child, mapping, values) for child in mapping[node]
        )
    return output


def fix_imbalance(node, mapping, values):

    children = mapping[node]

    weights = [compute_value(child, mapping, values) for child in children]

    odd_weight = -1
    for child, weight in zip(children, weights):
        if weights.count(weight) == 1:
            odd_node = child
            odd_weight = weight
            break

    common_weight = weights[0] if weights[0] != odd_weight else weights[1]

    if odd_weight == -1:
        return odd_weight

    if odd_node in mapping:
        value = fix_imbalance(odd_node, mapping, values)
        if value != -1:
            return value

    return common_weight - odd_weight + values[odd_node]


def solve_part2(input_):
    parents, values = transform_input(input_)

    return fix_imbalance(find_top(parents), parents, values)


def parse_args():
    parser = argparse.ArgumentParser(description="Solution to 2017 day 7")
    parser.add_argument(
        "file_name",
        type=str,
        default="year2017/day7/data/input.txt",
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
    "input1, output1", [("year2017/day7/data/test_input0.txt", "tknk")]
)
def testPart1(input1, output1):
    assert solve_part1(read_input(input1)) == output1


@pytest.mark.parametrize(
    "input2, output2", [("year2017/day7/data/test_input0.txt", 60)]
)
def testPart2(input2, output2):
    assert solve_part2(read_input(input2)) == output2
