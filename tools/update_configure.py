import re
import argparse
import sys

# Regex to find the file header
FILE_HEADER_RE = re.compile(r"^([\w\d\/\._-]+\.c):")

def update_configure(args):
    print(f"Reading splits file: {args.splits_file}")
    source_files = []
    with open(args.splits_file, 'r') as f:
        for line in f:
            if match := FILE_HEADER_RE.match(line):
                source_files.append(match.group(1))

    if not source_files:
        sys.exit("Error: No source files found in splits file.")

    print(f"Found {len(source_files)} source files to add.")

    # Generate the new block of Python code for the REL
    object_lines = []
    for sf in sorted(source_files):
        object_lines.append(f'                Object(NonMatching, "{sf}"),')
    objects_list_str = "\n".join(object_lines)

    new_rel_block = f"""        Rel(
            \"{args.module_name}\",
            [\n{objects_list_str}\n            ]\n        ),"""

    print("Reading objects.py...")
    with open(args.configure_in, 'r') as f:
        lines = f.readlines()

    # Insert it at the end of the libs list in game_libs().
    try:
        start = next(i for i, line in enumerate(lines) if line.rstrip() == "    libs = [")
        insertion_index = next(i for i in range(start, len(lines)) if lines[i].rstrip() == "    ]")
    except StopIteration:
        sys.exit("Error: Could not find the libs list in objects.py.")
    if not lines[insertion_index - 1].rstrip().endswith(","):
        lines[insertion_index - 1] = lines[insertion_index - 1].rstrip() + ",\n"

    print(f"Inserting new module configuration at line {insertion_index}")
    lines.insert(insertion_index, new_rel_block + '\n')

    print(f"Writing new configuration to {args.configure_out}...")
    with open(args.configure_out, 'w') as f:
        f.writelines(lines)

    print("Done.")

def main():
    parser = argparse.ArgumentParser(description="Update objects.py with new source files from a splits file.")
    parser.add_argument("--splits-file", required=True, help="Path to the splits.txt file containing the new source files.")
    parser.add_argument("--configure-in", required=True, help="Path to the input objects.py file.")
    parser.add_argument("--configure-out", required=True, help="Path to write the new objects.py file.")
    parser.add_argument("--module-name", required=True, help="Name of the REL module (e.g., 'menus').")
    args = parser.parse_args()
    update_configure(args)

if __name__ == "__main__":
    main()
