<div align="center">

<img src="assets/notiown-logo.svg" alt="Logo N Notiown" width="112" />

# NangorNotes: Notiown

Jurnal catatan terminal untuk menyusun halaman bertingkat, menulis blok teks dan checklist, serta menghubungkan ide dengan tag dan link.

![C](https://img.shields.io/badge/C-C11-18181B?style=for-the-badge&logo=c&logoColor=A8B9CC)
![Make](https://img.shields.io/badge/Build-Make-18181B?style=for-the-badge&logo=gnu&logoColor=A42E2B)

**Tugas Besar IF2110 Algoritma dan Pemrograman 2 2026/2027**

</div>

## Tentang

NangorNotes (Notiown) adalah aplikasi jurnal berbasis terminal yang terinspirasi dari aplikasi Notion untuk membuat dan mengelola catatan secara terstruktur. Pengguna dapat menyusun halaman dalam hierarki, mengisi halaman dengan blok teks dan checklist, memberi tag, serta menghubungkan halaman melalui link berarah. Aplikasi menyediakan pencarian judul dan tag, penelusuran jalur halaman maupun link, statistik halaman, analisis kata, dan riwayat undo/redo untuk perubahan blok. Jurnal dapat disimpan dan dimuat dalam format CSV, termasuk melalui fitur penyimpanan terenkripsi. Proyek ini dikembangkan dalam C untuk memenuhi Tugas Besar IF2110 Algoritma dan Pemrograman 2 tahun ajaran 2026/2027, dengan ADT yang dibangun untuk mengelola hierarki, relasi, dan urutan data jurnal.

### Anggota kelompok

| Anggota | NIM | 
| --- | --- | 
| Rafel Dzinun Muhammad |13525062 |
| Bryan Pamungkas Prahara | 13525092 |
| Ghina Emelia Yantes | 13525119 |
| Mochamad Fachri Alfaridzi | 13525128 | 

### Kontribusi

| Anggota | Kontribusi utama |
| --- | --- |
| Bryan Pamungkas Prahara | ADT Linked List dan Graph; fitur blok teks dan checklist (F05); riwayat undo/redo (B04); fitur link dan backlink (F06), termasuk integrasi dan pengujiannya. |
| Mochamad Fachri Alfaridzi | ADT Tree; fitur halaman (F02), pemindahan dan penghapusan halaman (F04), pencarian dan pengurutan halaman (F08), serta ADT Queue dan pencarian jalur link dengan BFS (B05). |
| Ghina Emelia Yantes | ADT sederhana (String, ID, counter ID, Page, Block, Tag, statistik halaman) dan ADT Multilist; program utama serta modul input dan tampilan terminal; manajemen tag (F07); perintah umum (F10); analisis kata kunci (B02); pencarian prefix dengan Trie (B03); kreativitas berupa banner ASCII, warna terminal, dan ringkasan jurnal (BXX). |
| Rafel Dzinun Muhammad | ADT mesin karakter/kata dan pembacaan CSV; inisialisasi serta validasi jurnal (F01), hierarki dan statistik (F03), simpan/muat CSV (F09), dan penyimpanan terenkripsi (B06). |


## Fitur dan cara menggunakan

| Fitur | Perintah | Cara menggunakan |
| --- | --- | --- |
| Memulai jurnal | Saat aplikasi dibuka | Masukkan path folder konfigurasi yang berisi enam CSV. Untuk jurnal contoh gunakan `sample-data/jurnal`; untuk mulai kosong gunakan `sample-data/kosong`. |
| Bantuan | `HELP;` | Menampilkan daftar perintah yang dikenali. |
| Halaman dan hierarki | `PAGEADD;`, `PAGETITLE;`, `TREE;`, `PATH;`, `PAGESTATS;`, `PAGEVIEW;`, `PAGEMOVE;`, `PAGEDELETE;`, `PAGES;` | Ikuti prompt untuk memasukkan ID halaman (`P1`, `P2`, dan seterusnya), ID parent atau judul. `TREE` menampilkan susunan, `PATH` jalur parent, `PAGESTATS` statistik subtree, dan `PAGEVIEW` isi halaman. Pemindahan membawa subhalaman; penghapusan juga menghapus subhalaman dan bloknya. |
| Blok teks | `BLOCKADD;`, `BLOCKEDIT;`, `BLOCKMOVE;`, `BLOCKDELETE;` | Pilih halaman/blok dan posisi sesuai prompt. Saat menambah blok, pilih `TEXT` atau `CHECK`. Masukkan teks pada prompt; teks boleh mengandung spasi dan diakhiri `;`. |
| Checklist | `CHECK;`, `UNDO;`, `REDO;` | `CHECK` mengubah status blok checklist menjadi `TODO` atau `DONE`. `UNDO` membatalkan perubahan blok terakhir dan `REDO` menerapkannya kembali. Riwayat undo/redo berlaku untuk edit teks, pindah blok, dan perubahan checklist. |
| Tag | `TAGADD;`, `TAGDELETE;`, `TAGLIST;`, `TAG;`, `UNTAG;`, `PAGETAGS;`, `TAGPAGES;` | Buat atau hapus tag, pasang/lepas tag pada halaman, lalu lihat tag suatu halaman atau semua halaman yang memakai tag. Penghapusan tag menghapus pemakaiannya dari seluruh halaman. |
| Link halaman | `LINK;`, `UNLINK;`, `LINKS;`, `BACKLINKS;`, `LINKPATH;` | Buat atau hapus link berarah dari halaman sumber ke tujuan. `LINKS` menampilkan tujuan, `BACKLINKS` menampilkan sumber, dan `LINKPATH` mencari jalur link terpendek. |
| Pencarian | `SEARCH;`, `SEARCH_PAGE;`, `SEARCH_TAG;`, `KEYWORDS;` | `SEARCH` mencari judul yang memuat teks tertentu; `SEARCH_PAGE` dan `SEARCH_TAG` mencari prefix judul/tag. `KEYWORDS` menghitung kata pada satu halaman beserta turunannya, atau seluruh jurnal jika memakai `P0`, lalu menampilkan sejumlah kata teratas sesuai input. |
| Simpan dan buka jurnal | `SAVE;`, `LOAD;` | Masukkan path folder. `SAVE` menulis jurnal ke folder tersebut; `LOAD` membaca jurnal dan meminta konfirmasi sebelum mengganti jurnal aktif. Folder harus memiliki berkas konfigurasi yang lengkap. |
| Penyimpanan terenkripsi | `SAVE_ENCRYPTED;`, `LOAD_ENCRYPTED;` | Masukkan path folder dan kunci enkripsi sesuai prompt. Saat membuka jurnal terenkripsi, aplikasi meminta konfirmasi sebelum mengganti jurnal aktif. |
| Jurnal baru dan keluar | `NEW;`, `QUIT;` | `NEW` meminta konfirmasi untuk mengosongkan jurnal. `QUIT` meminta konfirmasi jika ada perubahan yang belum disimpan. |

### Status fitur tugas besar

| Kode | Fitur | Status |
| --- | --- | --- |
| F00 | ADT dan modularisasi | Selesai |
| F01 | Inisialisasi dan pembacaan konfigurasi | Selesai |
| F02 | Manajemen halaman | Selesai |
| F03 | Hierarki, path, dan statistik subtree | Selesai |
| F04 | Pemindahan dan penghapusan halaman | Selesai |
| F05 | Blok teks dan checklist | Selesai |
| F06 | Link dan backlink | Selesai |
| F07 | Manajemen tag | Selesai |
| F08 | Pencarian substring dan pengurutan halaman | Selesai |
| F09 | Simpan dan muat CSV | Selesai |
| F10 | Perintah umum | Selesai |
| B01 | Git best practice | Selesai |
| B02 | Analisis kata kunci | Selesai |
| B03 | Pencarian prefix dengan Trie | Selesai |
| B04 | Undo/redo blok | Selesai |
| B05 | Jalur link terpendek dengan BFS | Selesai |
| B06 | Simpan/muat terenkripsi | Selesai |
| BXX | Kreativitas | Selesai: banner ASCII, warna terminal, dan ringkasan jurnal saat startup. |

Semua perintah ditulis sebagai **satu kata**, tidak peka huruf besar/kecil, dan diakhiri titik koma, misalnya `pageadd;`. Input ID memakai awalan `P` untuk halaman, `B` untuk blok, dan `T` untuk tag. Prompt teks menerima satu baris (maksimal 1024 karakter). Jika perintah mengubah data, perubahan ditandai belum tersimpan.

## Memulai

Kebutuhan: compiler C yang mendukung C11, `make`, dan lingkungan POSIX.

```sh
make
make run
```

Saat aplikasi meminta **folder konfigurasi**, masukkan salah satu path berikut dari root repositori:

| Path | Isi |
| --- | --- |
| `sample-data/jurnal` | Jurnal contoh dengan halaman, blok, tag, dan link. |
| `sample-data/kosong` | Jurnal kosong untuk mulai mencatat. |

Path dibaca relatif terhadap direktori kerja saat aplikasi dijalankan. Hasil kompilasi dibuat di `bin/` dan `build/`.

| Perintah terminal | Kegunaan |
| --- | --- |
| `make` | Mengompilasi aplikasi ke `bin/nangornotes`. |
| `make run` | Mengompilasi bila perlu, lalu menjalankan aplikasi. |
| `make clean` | Menghapus hasil kompilasi (`bin/` dan `build/`). |
| `make help` | Menampilkan target Makefile. |

## Data jurnal

Satu folder konfigurasi memuat enam berkas CSV berikut. `P0` adalah akar virtual dan tidak disimpan sebagai halaman.

| Berkas | Isi |
| --- | --- |
| `workspace.csv` | Versi skema dan counter ID berikutnya. |
| `pages.csv` | ID halaman, judul, dan relasi parent. |
| `blocks.csv` | Blok halaman: tipe, teks, posisi, serta status checklist. |
| `links.csv` | Link berarah antarhalaman. |
| `tags.csv` | Daftar tag. |
| `page_tags.csv` | Relasi halaman dengan tag. |

Untuk membuat folder data sendiri, salin `sample-data/kosong` lalu gunakan path salinan tersebut saat menjalankan aplikasi. Struktur dan format CSV dapat dilihat di [sample-data/README.md](sample-data/README.md). Hindari mengubah counter ID secara manual agar ID baru tidak bentrok.

## Penyimpanan terenkripsi

`SAVE_ENCRYPTED` dan `LOAD_ENCRYPTED` menyimpan dan memuat jurnal yang sama dengan `SAVE` dan `LOAD`, tetapi isi keenam CSV dienkripsi. `SAVE` dan `LOAD` biasa tetap tersedia.

```text
notiown > SAVE_ENCRYPTED;
Masukkan folder konfigurasi:
>>> data/rahasia;
Masukkan kunci enkripsi:
>>> KunciFrod2026;
Jurnal terenkripsi berhasil disimpan ke data/rahasia.
```

`LOAD_ENCRYPTED` meminta folder dan kunci dengan cara yang sama, menampilkan jumlah halaman, blok, dan tag yang terbaca, lalu meminta konfirmasi sebelum mengganti jurnal aktif.

### Cara kerja

1. **Kunci.** Kunci berupa satu kata (tanpa spasi) yang diakhiri `;`. Kunci diubah menjadi kunci 128 bit, yaitu empat bilangan 32 bit, dengan hash FNV-1a. Setiap bagian memakai nilai awal yang berbeda. Setelah kunci 128 bit terbentuk, buffer teks kunci diisi nol. Kunci tidak pernah ditulis ke file mana pun.
2. **Serialisasi di memori.** Setiap tabel diubah menjadi teks CSV di RAM memakai penulis CSV yang sama dengan `SAVE`, tanpa membuat file sementara.
3. **Enkripsi.** Teks CSV dienkripsi dengan algoritma XTEA (blok 64 bit, kunci 128 bit, 32 putaran) dalam mode CTR. Nonce 64 bit dibaca dari `/dev/urandom`, dan setiap file mendapat nonce sendiri. Nilai `nonce + i` dienkripsi dengan XTEA untuk menghasilkan keystream blok ke-`i`, lalu keystream di-XOR dengan teks CSV. Karena mode CTR simetris, dekripsi memakai operasi yang sama.
4. **Pemeriksaan isi.** Sebelum dienkripsi, checksum FNV-1a 32 bit dihitung dari teks CSV asli. Saat dekripsi, checksum dihitung ulang dan dibandingkan. Kunci yang salah atau file yang rusak menghasilkan checksum berbeda, sehingga pemuatan ditolak.
5. **Penulisan file.** Hasil enkripsi ditulis ke file bernama asli dengan tambahan ekstensi `.enc`, misalnya `pages.csv.enc`. Folder tujuan beserta direktori induk yang belum tersedia dibuat secara bertahap. Jika terjadi kegagalan penyimpanan, program menampilkan pesan kesalahan sesuai penyebab yang terdeteksi.

Setiap file `.enc` memiliki format berikut:

| Bagian | Ukuran | Isi |
| --- | --- | --- |
| Penanda | 4 byte | Teks `NENC` |
| Nonce | 8 byte | Nonce XTEA-CTR (big-endian) |
| Checksum | 4 byte | FNV-1a dari CSV asli (big-endian) |
| Data | sisa file | CSV terenkripsi, panjangnya sama dengan CSV asli |

### Penjelasan Enkripsi

`LOAD_ENCRYPTED` mendekripsi setiap file di RAM, lalu membacanya menggunakan parser dan validasi yang sama seperti `LOAD` biasa. Proses pemuatan mengikuti urutan `workspace`, `pages`, `tags`, `blocks`, `links`, dan `page_tags` agar seluruh dependensi data terpenuhi.

Seluruh data dimuat terlebih dahulu ke Workspace sementara. Jurnal aktif hanya diganti setelah keenam file berhasil dimuat dan pengguna mengonfirmasi penggantian dengan menjawab `Y`. Jika file tidak ditemukan, format file tidak valid, kunci tidak sesuai, atau data rusak, program menampilkan pesan kesalahan sesuai penyebab yang dapat dideteksi. Kegagalan proses dekripsi maupun pemuatan tidak mengubah jurnal aktif.


### Catatan penggunaan

- Simpan jurnal terenkripsi di folder terpisah dari folder konfigurasi biasa, misalnya `data/rahasia`.
- Kunci tidak dapat dipulihkan. Tanpa kunci yang sama, isi jurnal tidak dapat dibaca kembali.
- Checksum FNV-1a berfungsi untuk mendeteksi kunci yang salah dan kerusakan file, bukan sebagai tanda tangan kriptografis. Fitur ini dirancang agar catatan tidak mudah dibaca orang lain, bukan sebagai pengganti alat enkripsi profesional.

## Kreativitas

Selain fitur jurnal, aplikasi menampilkan banner ASCII NangorNotes, warna terminal saat dijalankan secara interaktif, dan ringkasan jumlah halaman, blok, checklist, tag, link, serta counter ID setelah konfigurasi berhasil dimuat.

## Struktur data

Workspace menyimpan satu salinan data jurnal aktif dan menghubungkan setiap jenis data dengan ADT yang sesuai. Struktur berikut mendukung operasi halaman, pencarian relasi, pengurutan blok, dan riwayat perubahan.

| Struktur data | Bentuk dan isi | Peran di aplikasi |
| --- | --- | --- |
| **Tree halaman** | Tree berakar di `P0`; tiap node menyimpan halaman, parent, anak pertama, dan saudara berikutnya. | Menjaga hierarki parent–subhalaman. Dipakai untuk menampilkan pohon/jalur, menghitung statistik subtree, mencari kata dalam subtree, serta memindahkan atau menghapus satu subtree. |
| **Graph link** | Graph berarah dengan vertex per halaman dan edge dari halaman sumber ke halaman tujuan. | Menyimpan link antarhalaman. Arah link dipertahankan; pencarian `LINKPATH` menggunakan queue untuk mencari jalur terpendek. |
| **Multilist relasi tag** | Satu node relasi halaman–tag terhubung pada rantai milik halaman dan rantai milik tag. Katalog nama tag disimpan dalam array terurut. | Memudahkan melihat tag pada halaman maupun halaman yang memakai tag, tanpa menyimpan relasi ganda. |
| **Linked list blok per halaman** | Setiap halaman memiliki list berurutan yang berisi referensi ke blok; data blok disimpan terpisah dan dikenali dengan ID global. | Menjaga urutan blok, menyisipkan/menghapus blok, dan memindahkan posisi blok dalam halaman. |
| **Stack undo dan redo** | Dua stack menyimpan snapshot blok dan posisinya; stack berada di memori selama sesi berjalan. | Membatalkan atau menerapkan kembali edit teks, perpindahan blok, dan perubahan status checklist. Riwayat tidak disimpan ke CSV. |
| **Counter ID** | Counter berikutnya untuk halaman (`P`), blok (`B`), dan tag (`T`). | Membuat ID baru tetap unik dan berurutan. Nilai counter disimpan di `workspace.csv`. |
| **Queue** | Antrean FIFO sementara yang digunakan saat penelusuran graph. | Mendukung penelusuran breadth-first untuk mencari jalur link terpendek. Queue dibuat dan dibersihkan selama operasi, bukan disimpan sebagai data jurnal. |
| **Trie** | Prefix tree dari judul halaman atau nama tag dalam huruf kecil; tiap node menyimpan anak pertama, saudara berikutnya, dan data yang kuncinya berakhir di node itu. | Mendukung `SEARCH_PAGE` dan `SEARCH_TAG`. Trie dibangun dari data terbaru setiap kali perintah dijalankan, lalu dibebaskan. |

Secara ringkas, halaman dan blok disimpan sebagai record terpisah lalu dirujuk oleh tree/list; link serta relasi tag memiliki struktur khusus agar mudah ditelusuri dari kedua arah. Saat menyimpan jurnal, data aktif diserialisasi ke enam CSV di atas.

## Pengembangan dan driver

Source aplikasi dan ADT berada di `src/`. Driver untuk menguji modul secara terpisah diletakkan di `drivers/` dan dikompilasi tanpa `src/main.c`.

```sh
make run-driver DRIVER=drivers/tree_driver.c
```

Ganti nama file dengan driver yang ingin dijalankan, misalnya `make run-driver DRIVER=drivers/block_driver.c` untuk ADT Block. `make driver DRIVER=drivers/block_driver.c` hanya mengompilasi driver; binary berada di `bin/drivers/`. Daftar driver dan cara menjalankannya dijelaskan di [drivers/README.md](drivers/README.md).

## Struktur repositori

```text
.
├── assets/
│   └── notiown-logo.svg      # Logo program
├── Makefile
├── README.md
├── doc/
├── drivers/                 # Driver ADT dan fitur
├── sample-data/
│   ├── jurnal/              # Jurnal contoh
│   └── kosong/              # Jurnal kosong
└── src/
    ├── adt/                 # Implementasi dan header ADT
    ├── fitur/               # Fitur dan perintah aplikasi
    ├── io/                  # Input dan tampilan terminal
    └── main.c               # Titik masuk program
```
