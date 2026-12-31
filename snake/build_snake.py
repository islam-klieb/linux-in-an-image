# The game's code  ->  a program for our CPU  ->  ../linux/files/bin/snake
# Needs: gcc-riscv64-unknown-elf, picolibc-riscv64-unknown-elf
import struct
import subprocess

TOOL = "riscv64-unknown-elf-"
CPU = ["-march=rv32im_zifencei", "-mabi=ilp32", "-mcmodel=medany", "-mno-relax"]


def run(*command):
    return subprocess.run(command, check=True, capture_output=True, text=True).stdout


run(TOOL + "gcc", "--specs=picolibc.specs", *CPU, "-O2", "-w", '-DVERSION="1.0.1"', "-nostartfiles", "-T", "flat.ld",
    "-Wl,--no-relax", "-Wl,--emit-relocs", "-Wl,--no-warn-rwx-segments",
    "start.S", "snake.c", "support.c", "-o", "snake.elf")
run(TOOL + "objcopy", "-O", "binary", "snake.elf", "snake.bin")

with open("snake.bin", "rb") as file:
    code = file.read()
end = next(int(line.split()[1], 16) for line in run(TOOL + "readelf", "-sW", "snake.elf").splitlines()
           if line.endswith(" _end"))
code += b"\0" * (end - 64 - len(code))

# Every place that holds an address (see fixAddresses in support.c)
places = []
inside = False
for line in run(TOOL + "readelf", "-rW", "snake.elf").splitlines():
    if line.startswith("Relocation section"):
        inside = "debug" not in line
    part = line.split()
    if inside and len(part) >= 4 and part[2] in ("R_RISCV_32", "R_RISCV_HI20") and int(part[3], 16) != 0:
        places.append(int(part[0], 16))
code += struct.pack(f"<{len(places) + 1}I", len(places), *places)

# The small header that this Linux wants (the "bFLT" format)
size = 64 + len(code)
program = struct.pack(">4s15I", b"bFLT", 4, 64, size, size, size, 64 * 1024, size, 0, 1, 0, 0, 0, 0, 0, 0) + code


with open("../linux/files/bin/snake", "wb") as file:
    file.write(program)
print("snake", size, "bytes")
subprocess.run(["python3", "../linux/pack_files.py"], check=True)
