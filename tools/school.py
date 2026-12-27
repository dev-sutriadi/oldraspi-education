"""Audit the pinned checkout or render licensed SVGs from the bundled archive."""
import gzip
import hashlib
from pathlib import Path
import subprocess
import sys
import tarfile
import tempfile
import xml.etree.ElementTree as ET

folder = Path("assets/kalzium")
archive = folder / "school.tar.gz"
skip = {2, 3, 74, 9, 54, 60, 83}
numbers = range(1,119)
manifest = Path("docs/kalzium.sha256")

def check(n, data):
    root = ET.fromstring(data)
    artists = ["".join(c.itertext()).strip() for c in root.findall(".//{*}creator")]
    licenses = [c.get("{http://www.w3.org/1999/02/22-rdf-syntax-ns#}resource")
                for c in root.findall(".//{*}license")]
    if (artists != ["Jarle Akselsen"] or licenses != ["http://creativecommons.org/licenses/GPL/2.0/"]
            or root.findall(".//{*}image")):
        raise ValueError(f"Review metadata for {n}.svg")

def audit(root):
    sums = [line for line in manifest.read_text().splitlines() if "iconsets/" not in line]
    with gzip.GzipFile(str(archive),"wb",mtime=0) as stream, tarfile.open(mode="w",fileobj=stream) as out:
        for n in numbers:
            path = f"data/iconsets/school/{n}.svg"
            data = (root / path).read_bytes()
            sums.append(hashlib.sha256(data).hexdigest()+"  "+path)
            if n not in skip:
                check(n,data)
                info = tarfile.TarInfo(f"{n}.svg")
                info.size = len(data)
                with (root / path).open("rb") as svg:
                    out.addfile(info,svg)
    manifest.write_text("\n".join(sums)+"\n")

def render(tool):
    sums = dict(line.split()[::-1] for line in manifest.read_text().splitlines())
    target = folder / "school.rgb565.gz"
    with tarfile.open(archive) as src, tempfile.TemporaryDirectory() as tmp, \
            gzip.GzipFile(str(target),"wb",mtime=0) as output:
        svg, rgb = Path(tmp)/"in.svg", Path(tmp)/"out.rgb565"
        for n in numbers:
            if n in skip:
                output.write(bytes(96*96*2))
                continue
            data = src.extractfile(f"{n}.svg").read()
            if hashlib.sha256(data).hexdigest()!=sums[f"data/iconsets/school/{n}.svg"]:
                raise ValueError(f"Unexpected source {n}")
            check(n,data)
            svg.write_bytes(data)
            subprocess.run([tool,svg,rgb],check=True)
            pixels = rgb.read_bytes()
            if len(pixels)!=96*96*2:
                raise ValueError(f"Invalid image {n}")
            output.write(pixels)

if __name__ == "__main__":
    if len(sys.argv)==3 and sys.argv[1]=="audit":
        audit(Path(sys.argv[2]))
    elif len(sys.argv)==3 and sys.argv[1]=="render":
        render(sys.argv[2])
    else:
        sys.exit("school.py audit PATH_TO_KALZIUM | render PATH_TO_RENDER")
