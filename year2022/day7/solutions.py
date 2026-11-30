#!/usr/bin/env python3
import argparse
import pytest
import time

from collections import defaultdict


def transform_input(input_):

    tree = defaultdict(list)
    cwd = ["/"]

    for line in input_.splitlines():
        if line.startswith("$ cd "):
            folder = line.split()[-1]
            if folder == "/":
                cwd = ["/"]
            elif folder == "..":
                cwd.pop()
            else:
                cwd.append(folder)
        elif "$" != line[0]:
            tree["".join(cwd)].append(line.split())
    return tree


def read_input(file_name):
    with open(file_name, "r") as f:
        return f.read()


def compute_directory_size(cwd,tree,cache):
    size = 0
    for entry in tree[cwd]:
        if entry[0] == "dir":
            child = cwd + entry[-1]
            size += compute_directory_size(child,tree,cache)
        else:
            size += int(entry[0])
    cache[cwd] = size
    return size

def compute_directory_sizes(tree):
    dir_sizes = {}
    compute_directory_size("/",tree,dir_sizes)
    return dir_sizes


def solve_part1(input_):
    directory_sizes = compute_directory_sizes(transform_input(input_))
    return sum(size for size in directory_sizes.values() if size <= 100000)


def solve_part2(input_):
    directory_sizes = compute_directory_sizes(transform_input(input_))

    free_space = 30000000 - (70000000 - directory_sizes["/"])
    return min(size for size in directory_sizes.values() if size >= free_space)


def parse_args():
    parser = argparse.ArgumentParser(description="Solution to 2022 day 7")
    parser.add_argument(
        "file_name",
        type=str,
        default="year2022/day7/data/input.txt",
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
    "input1, output1", [("year2022/day7/data/test_input0.txt", 95437)]
)
def testPart1(input1, output1):
    assert solve_part1(read_input(input1)) == output1


@pytest.mark.parametrize(
    "input2, output2", [("year2022/day7/data/test_input0.txt", 24933642)]
)
def testPart2(input2, output2):
    assert solve_part2(read_input(input2)) == output2
