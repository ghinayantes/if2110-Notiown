"""Uji terminal F06; hanya alat pengujian, bukan bagian aplikasi C.

Jalankan dari root repositori: python3 drivers/linkcommand_test.py [path-binary]
Input/output pengujian disimpan di memori, tanpa menulis file konfigurasi.
"""

import re
import subprocess
import sys
from pathlib import Path


BINARY = str(Path(sys.argv[1] if len(sys.argv) > 1 else "bin/nangornotes").resolve())
DIRTY = "Ada perubahan yang belum disimpan."
PASSED = 0


def run(commands, folder="sample-data/jurnal", quit=True):
    text = folder + ";\n" + commands
    if quit:
        text += "\nQUIT;\nY;\n"
    result = subprocess.run(
        [BINARY], input=text, text=True, capture_output=True, timeout=10
    )
    if result.returncode != 0 or result.stderr:
        raise AssertionError(f"Program gagal: {result.returncode}\n{result.stderr}\n{result.stdout}")
    return result.stdout


def check(name, condition, output=""):
    global PASSED
    if not condition:
        raise AssertionError(f"{name}\n{output}")
    PASSED += 1
    print(f"[PASS] {name}")


def pages(output):
    return [int(number) for number in re.findall(r"\[P(\d+)\]", output)]


def unchanged(name, output):
    check(name, DIRTY not in output and "Link berhasil" not in output, output)


out = run("HELP;")
for command in ("LINK", "UNLINK", "LINKS", "BACKLINKS"):
    check(f"{command} muncul di HELP", re.search(rf"^{command}\s+- ", out, re.M), out)
unchanged("HELP tidak mengubah jurnal", out)

out = run("LINK;\nP1;\nP2;\nLINKS;\nP1;\nBACKLINKS;\nP2;")
check("contoh F06: LINK berhasil", "Link berhasil ditambahkan." in out, out)
check("contoh F06: dua arah penelusuran benar", pages(out) == [2, 1], out)
check("LINK meminta konfirmasi keluar karena dirty", DIRTY in out, out)

out = run("UNLINK;\nP2;\nP3;\nLINKS;\nP2;\nBACKLINKS;\nP3;")
check("contoh F06: UNLINK berhasil", "Link berhasil dihapus." in out, out)
check("LINKS setelah penghapusan kosong", "Belum ada halaman yang dirujuk." in out, out)
check("BACKLINKS setelah penghapusan kosong", "Belum ada halaman yang merujuk." in out, out)
check("UNLINK menandai dirty", DIRTY in out, out)

out = run("LINKS;\nP2;\nBACKLINKS;\nP1;\nLINKS;\nP1;\nBACKLINKS;\nP2;")
check("link hasil load dapat ditelusuri", pages(out) == [3, 3], out)
unchanged("LINKS/BACKLINKS tidak menandai dirty", out)

for command in ("LINK", "UNLINK"):
    out = run(f"{command};\nP1;\nP1;")
    check(f"{command} menolak self-link", "tidak dapat menautkan dirinya sendiri" in out, out)
    unchanged(f"{command} self-link tidak mengubah data", out)

out = run("LINK;\nP2;\nP3;\nLINKS;\nP2;")
check("link sample duplikat ditolak", "sudah ada" in out and pages(out) == [3], out)
unchanged("duplikat tidak menandai dirty", out)
out = run("UNLINK;\nP1;\nP2;\nLINKS;\nP1;")
check("UNLINK link yang tidak ada ditolak", "tidak ditemukan" in out, out)
unchanged("UNLINK gagal tidak menandai dirty", out)

invalid_ids = ("P0", "P99", "B1", "T1", "p1", "P01", "P-1", "P+1",
               "P1.0", "P", "P2147483648", "P1 P2", "P" + "1" * 300, "")
for command in ("LINK", "UNLINK", "LINKS", "BACKLINKS"):
    for value in invalid_ids:
        out = run(f"{command};\n{value};")
        check(f"{command}: tolak ID awal {value[:20]!r}",
              "tidak valid" in out or "tidak ditemukan" in out or "harus berupa satu kata" in out, out)
        unchanged(f"{command}: ID awal invalid tidak mengubah data", out)
        check(f"{command}: gagal awal tidak meminta tujuan",
              "Masukkan ID halaman tujuan:" not in out, out)

for command in ("LINK", "UNLINK"):
    for value in invalid_ids:
        out = run(f"{command};\nP1;\n{value};")
        check(f"{command}: tolak tujuan {value[:20]!r}",
              "tidak valid" in out or "tidak ditemukan" in out or "harus berupa satu kata" in out, out)
        unchanged(f"{command}: tujuan invalid tidak mengubah data", out)

for command in ("LINK", "UNLINK", "LINKS", "BACKLINKS"):
    out = run(f"{command};\nP1", quit=False)
    check(f"{command}: EOF tanpa mark pada input awal ditolak",
          "Input harus diakhiri ';'." in out, out)
    check(f"{command}: EOF tidak menghasilkan sukses/daftar",
          "Link berhasil" not in out and not pages(out), out)
    out = run(f"{command};\n", quit=False)
    check(f"{command}: EOF tanpa ID berhenti aman", "Link berhasil" not in out, out)

for command in ("LINK", "UNLINK"):
    out = run(f"{command};\nP1;\nP2", quit=False)
    check(f"{command}: EOF tanpa mark pada tujuan ditolak",
          "Input harus diakhiri ';'." in out and "Link berhasil" not in out, out)

out = run("LINK;\nP1\n;\nP2\n;\nLINKS;\nP1\n;")
check("mark pada baris berikutnya tetap diterima", pages(out) == [2], out)

out = run("LINK;\nP1;\nP2;\nLINK;\nP2;\nP1;\nUNLINK;\nP1;\nP2;\n"
          "LINKS;\nP1;\nLINKS;\nP2;\nBACKLINKS;\nP1;")
check("UNLINK tidak menghapus arah balik/link lain", pages(out) == [1, 3, 2, 3], out)
check("arah sumber yang dihapus menjadi kosong", "Belum ada halaman yang dirujuk." in out, out)

extra_pages = "".join(f"PAGEADD;\nP0;\nHalaman {i};\n" for i in range(4, 11))
out = run(extra_pages + "LINK;\nP1;\nP10;\nLINK;\nP1;\nP3;\nLINK;\nP1;\nP2;\n"
          "LINK;\nP10;\nP1;\nLINK;\nP2;\nP1;\nLINKS;\nP1;\nBACKLINKS;\nP1;")
check("LINKS dan BACKLINKS terurut angka, bukan leksikografis",
      pages(out) == [2, 3, 10, 2, 3, 10], out)

out = run("PAGETITLE;\nP3;\nJudul Baru;\nLINKS;\nP2;\nBACKLINKS;\nP1;")
check("daftar menggunakan judul terbaru", out.count("[P3] Judul Baru") == 2, out)

out = run("PAGEVIEW;\nP3;\nLINK;\nP1;\nP2;\nUNLINK;\nP2;\nP3;\nPAGEVIEW;\nP3;")
views = re.findall(r"\[P3\] Portal Kampus\n.*?Subhalaman: \(kosong\)", out, re.S)
check("parent, lokasi, tag, blok dan checklist PAGEVIEW tetap",
      len(views) == 2 and views[0] == views[1], out)

out = run("PAGEADD;\nP0;\nSumber;\nPAGEADD;\nP0;\nTujuan;\nLINK;\nP1;\nP2;\n"
          "LINKS;\nP1;\nBACKLINKS;\nP2;", folder="sample-data/kosong")
check("halaman baru langsung dapat memakai F06", pages(out) == [2, 1], out)
check("judul halaman baru ditampilkan", "[P2] Tujuan" in out and "[P1] Sumber" in out, out)
out = run("LINKS;\nP1;", folder="sample-data/kosong")
unchanged("query jurnal kosong tidak mengubah data", out)

out = run("LINK;\nP1;\nP2;\nNEW;\nY;\nLINKS;\nP1;\nBACKLINKS;\nP2;")
check("NEW membuang halaman/link lama", out.count("tidak ditemukan.") == 2, out)
check("NEW mengembalikan dirty menjadi false", DIRTY not in out, out)

out = run("link;\nP1;\nP2;\nlinks;\nP1;\nbacklinks;\nP2;\nunlink;\nP1;\nP2;")
check("dispatcher menerima nama command huruf kecil",
      pages(out) == [2, 1] and "Link berhasil dihapus." in out, out)

print(f"\nHasil: {PASSED} pemeriksaan terminal lulus")
