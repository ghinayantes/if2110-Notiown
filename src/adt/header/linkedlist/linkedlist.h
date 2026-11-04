#ifndef LINKEDLIST_H
#define LINKEDLIST_H

#include "boolean.h"

/* Tipe blok didefinisikan oleh modul blok; list hanya menyimpan referensinya. */
struct Block;

typedef struct LinkedListNode {
    struct Block *block;
    struct LinkedListNode *next;
} LinkedListNode;

typedef struct {
    LinkedListNode *first;
} LinkedList;

/* List valid: rangkaian berhingga tanpa siklus, berakhir pada NULL.
   first == NULL berarti kosong; posisi dimulai dari 1.
   List memiliki node, bukan data blok; blok harus tetap hidup selama dirujuk.
   Jangan membuat dua pemilik node dengan menyalin list berisi node. */

/* Membentuk linked list kosong.
   I.S. list tidak NULL; *list belum diinisialisasi atau sudah kosong.
   F.S. list->first == NULL.
   Gunakan clearList untuk membersihkan list berisi node. */
void createList(LinkedList *list);

/* I.S. list sudah diinisialisasi dan valid.
   Mengembalikan true jika kosong, false jika tidak kosong. List tidak berubah. */
boolean isListEmpty(LinkedList list);

/* I.S. list sudah diinisialisasi dan valid; jumlah node muat dalam int.
   Mengembalikan jumlah node (0 jika kosong). List tidak berubah. */
int listLength(LinkedList list);

/* Menyisipkan referensi blok; keunikan ID global diatur modul jurnal.
   I.S. list tidak NULL; *list sudah diinisialisasi dan valid; panjang akhir muat dalam int.
   F.S. Mengembalikan true jika block tidak NULL, posisi 1..n+1 (n = panjang awal),
        dan alokasi berhasil; node disisipkan tanpa mengubah urutan relatif node lama.
        Jika gagal, mengembalikan false dan list tidak berubah.
        Data blok tidak disalin atau diubah. */
boolean insertList(LinkedList *list, struct Block *block, int posisi);

/* Menghapus satu node dan mengembalikan referensi blok melalui *block.
   I.S. list tidak NULL; *list valid; node berasal dari insertList.
        Jika block tidak NULL, menunjuk variabel keluaran di luar node list.
   F.S. Posisi 1..n dan block tidak NULL: node dibebaskan, *block diisi, hasil true.
        Jika gagal, hasil false; list dan variabel keluaran tidak berubah.
        Data blok tidak dibebaskan atau diubah. */
boolean deleteList(LinkedList *list, int posisi, struct Block **block);

/* Memindahkan node dalam list yang sama; tujuan adalah posisi akhir node.
   I.S. list tidak NULL; *list sudah diinisialisasi dan valid.
   F.S. Jika asal dan tujuan dalam 1..n, node dipindahkan dan hasil true.
        Posisi sama tetap berhasil. Jika tidak valid, hasil false; list tetap.
        Tidak ada alokasi/pembebasan; jumlah node dan data blok tidak berubah. */
boolean moveList(LinkedList *list, int asal, int tujuan);

/* Mengosongkan list dan membebaskan seluruh node milik list.
   I.S. list tidak NULL; *list sudah diinisialisasi dan valid;
        seluruh node berasal dari insertList dan hanya dimiliki list ini.
   F.S. Seluruh node dibebaskan; list->first == NULL. Data blok tetap utuh.
        Referensi node lama tidak berlaku. Aman dipanggil pada list kosong. */
void clearList(LinkedList *list);

#endif
