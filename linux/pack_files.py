# Everything inside files/  ->  extra.cpio, which Linux adds to itself when it starts
import os


def entry(name, data, mode):
    name = name.encode() + b"\0"
    fields = [0, mode, 0, 0, 1, 0, len(data), 0, 0, 0, 0, len(name), 0]
    head = b"070701" + b"".join(b"%08X" % field for field in fields) + name
    head += b"\0" * (-len(head) % 4)
    return head + data + b"\0" * (-len(data) % 4)


here = os.path.dirname(os.path.abspath(__file__))
result = b""
for folder in ["etc", "bin"]:
    for name in sorted(os.listdir(os.path.join(here, "files", folder))):
        with open(os.path.join(here, "files", folder, name), "rb") as file:
            data = file.read()
        if b"\0" not in data:
            data = data.replace(b"\r\n", b"\n")  # Windows line ends confuse Linux
        result += entry(folder + "/" + name, data, 0o100755 if folder == "bin" else 0o100644)
        print(folder + "/" + name, len(data), "bytes")
result += entry("TRAILER!!!", b"", 0)

with open(os.path.join(here, "extra.cpio"), "wb") as file:
    file.write(result)
