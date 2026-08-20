#!/usr/bin/env python3

import csv
import subprocess
import sys
from datetime import datetime
from pathlib import Path


RAM_TOTAL = 128 * 1024

SCRIPT_DIR = Path(__file__).resolve().parent
REPO_ROOT = SCRIPT_DIR.parent
CSV_PATH = REPO_ROOT / "memory_usage.csv"


def run_command(args):
    result = subprocess.run(
        args,
        capture_output=True,
        text=True,
        check=True,
    )

    return result.stdout.strip()


def get_git_info():
    try:
        commit = run_command([
            "git",
            "-C",
            str(REPO_ROOT),
            "rev-parse",
            "--short",
            "HEAD",
        ])

        status = run_command([
            "git",
            "-C",
            str(REPO_ROOT),
            "status",
            "--porcelain",
        ])

        dirty = "YES" if status else "NO"

        return commit, dirty

    except Exception:
        return "unknown", "unknown"


def read_elf_size(elf_path):
    output = run_command([
        "rx-elf-size",
        str(elf_path),
    ])

    lines = [
        line
        for line in output.splitlines()
        if line.strip()
    ]

    if len(lines) < 2:
        raise RuntimeError(
            "Unexpected rx-elf-size output"
        )

    fields = lines[-1].split()

    text_size = int(fields[0])
    data_size = int(fields[1])
    bss_size = int(fields[2])

    return (
        text_size,
        data_size,
        bss_size,
    )


def main():
    if len(sys.argv) != 2:
        print(
            "usage: log_sakura_memory.py <elf>"
        )
        return 1

    elf_path = Path(sys.argv[1])

    if not elf_path.exists():
        print(
            f"ELF not found: {elf_path}"
        )
        return 1

    text_size, data_size, bss_size = \
        read_elf_size(elf_path)

    static_ram = (
        data_size +
        bss_size
    )

    ram_free = (
        RAM_TOTAL -
        static_ram
    )

    ram_usage_percent = (
        static_ram *
        100.0 /
        RAM_TOTAL
    )

    commit, dirty = get_git_info()

    file_exists = CSV_PATH.exists()

    with CSV_PATH.open(
        "a",
        newline="",
    ) as file:

        writer = csv.writer(file)

        if not file_exists:
            writer.writerow([
                "timestamp",
                "commit",
                "dirty",
                "text",
                "data",
                "bss",
                "static_ram",
                "ram_free",
                "ram_usage_percent",
            ])

        writer.writerow([
            datetime.now().isoformat(
                timespec="seconds"
            ),
            commit,
            dirty,
            text_size,
            data_size,
            bss_size,
            static_ram,
            ram_free,
            f"{ram_usage_percent:.2f}",
        ])

    print(
        "Memory:"
        f" text={text_size}"
        f" data={data_size}"
        f" bss={bss_size}"
        f" static_ram={static_ram}"
        f" free={ram_free}"
        f" ({ram_usage_percent:.2f}%)"
    )

    return 0


if __name__ == "__main__":
    sys.exit(main())