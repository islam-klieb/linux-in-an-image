# cpu.wasm + Linux + a page  ->  name.html  ->  name.png (the same page, inside an image)
#   python3 pack.py linux page.html ../linux cover.png
import base64
import gzip
import json
import os
import struct
import sys
import zlib

name, page_file, folder, cover_file = sys.argv[1:5]


def read(path):
    with open(path, "rb") as file:
        return file.read()


def pack(data):
    return base64.b64encode(gzip.compress(data, 9, mtime=0)).decode()


# 1. One page that holds everything
files = {
    "wasm": pack(read("cpu.wasm")),
    "image": pack(read(folder + "/Image")),
    "tree": pack(read(folder + "/machine.dtb")),
    "extra": pack(read(folder + "/extra.cpio") if os.path.exists(folder + "/extra.cpio") else b""),
}
page = read(page_file).decode()
page = page.replace("/*XTERM_CSS*/", read("xterm.css").decode())
page = page.replace("/*XTERM_JS*/", read("xterm.js").decode().replace("</script", "<\\/script"))
page = page.replace("/*CPU_JS*/", read("cpu.js").decode())
page = page.replace("/*FILES*/", json.dumps(files))
page = page.encode()
with open(name + ".html", "wb") as file:
    file.write(page)

# 2. The same page, packed as text, with a small script that unpacks it
loader = (
    '<html><body style="background:#14161f;color:#14161f">'
    '<script type="text/plain" id="page">' + pack(page) + "</script>"
    "<script>"
    '(async()=>{const t=document.getElementById("page").textContent;'
    "const b=Uint8Array.from(atob(t),c=>c.charCodeAt(0));"
    'const s=new Blob([b]).stream().pipeThrough(new DecompressionStream("gzip"));'
    "const h=await new Response(s).text();"
    "document.open();document.write(h);document.close();})()"
    "</script><!--"
).encode()


# 3. Put that text inside the picture. A PNG is a list of chunks,
#    and picture viewers skip the text ones.
def chunk(kind, data):
    return struct.pack(">I", len(data)) + kind + data + struct.pack(">I", zlib.crc32(kind + data))


cover = read(cover_file)
after_header = 8 + 25  # signature + IHDR
text = chunk(b"tEXt", b"Author\0Islam-klieb") + chunk(b"tEXt", b"Comment\0" + loader)
picture = cover[:after_header] + text + cover[after_header:]
assert b"-->" not in picture[after_header + len(text) - 4:]

with open(name + ".png", "wb") as file:
    file.write(picture)

print(name + ".html", len(page), "bytes")
print(name + ".png ", len(picture), "bytes")
