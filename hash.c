#include "DS.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*
  Оюутны мэдээлэл оруулах функц: `p_hash`-ын зааж байгаа хайш хүснэгтэд
  `x`-д хадгалсан оюутны мэдээллийг оруулна.
 */

void ht_insert(HashTable *p_hash, const Student x)
{
        int h = ht_hash(x.id);
        Elm *p_elm = l_search(&p_hash->h[h], x.id);
        if (p_elm == NULL)
                l_push_back(&p_hash->h[h], x);
}


/*
  Хайш тооцоолох функц: `s` тэмдэгтэн цувааны хайшыг тооцоолоод,
  тооцоолсон хайшыг буцаах функц.
 */
int ht_hash(const char s[])
{
        unsigned long long hash = 0;
        int i;
        for (i = 0; s[i] != '\0'; i++) {
                hash = hash * 31 + (unsigned char)s[i];
        }
        return (int)(hash % (unsigned long long)HASH_TABLE_SIZE);
}

/*
  Хайш хүснэгтийн утгуудыг эхлүүлэх функц:  Хайш хүснэгтийн бүх элементийн `head`, `tail` утгуудад
  `NULL` оноох ёстой.
 */
void ht_init(HashTable *p_hash)
{
        int i;
        p_hash->h = (List *)malloc(sizeof(List) * HASH_TABLE_SIZE);

        if (p_hash->h == NULL) {
                fprintf(stderr, "Memory allocation failed\n");
                exit(1);
        }

        p_hash->len = 0;

        for (i = 0; i < HASH_TABLE_SIZE; i++) {
                p_hash->h[i].head = NULL;
                p_hash->h[i].tail = NULL;
                p_hash->h[i].len = 0;
        }
}

/*
  Хайх функц: `p_hash`-ыг зааж буй хайш хүснэгтээс `id`-тай оюутныг хайж,
  олдсон оюутны хаягийг буцаах функц. Олдохгүй бол `NULL` хаяг буцаана.
 */
Student *ht_search(HashTable *p_hash, const char id[])
{
        int h = ht_hash(id);
        Elm *p_elm = l_search(&p_hash->h[h], id);

        if (p_elm == NULL)
                return NULL;

        return &p_elm->x;
}

/*
  Мэдээлэл өөрчлөх функц: `p_hash`-ыг зааж буй хайш хүснэгтээс `x.id`-аар
  оюутныг хайж олоод, овог нэрийг `x.ner`, `x.ovog`-оор солино.
  Олдохгүй бол `x` оюутныг шинээр оруулна.
 */
void ht_update(HashTable *p_hash, const Student x)
{
        Student *p = ht_search(p_hash, x.id);

        if (p != NULL) {
                strcpy(p->ovog, x.ovog);
                strcpy(p->ner, x.ner);
        } else {
                ht_insert(p_hash, x);
        }
}

/*
  Устгах функц: `p_hash`-ыг зааж буй хайш хүснэгтээс `id`-тай оюутныг хайж
  олж устгана. Олдохгүй бол юу ч хийхгүй.
 */
void ht_del(HashTable *p_hash, const char id[])
{
        int h = ht_hash(id);

        Elm *p = p_hash->h[h].head;
        Elm *prev = NULL;

        while (p != NULL) {
                if (strcmp(p->x.id, id) == 0) {
                        if (prev == NULL)
                                p_hash->h[h].head = p->next;
                        else
                                prev->next = p->next;

                        if (p == p_hash->h[h].tail)
                                p_hash->h[h].tail = prev;

                        free(p);
                        p_hash->h[h].len--;
                        return;
                }

                prev = p;
                p = p->next;
        }
}

/*
  Хайш хүснэгтийг чөлөөлөх: Ойн цоорхой үүсгэлгүй, бүх элементийг устган, хаягийг чөлөөлнө.
 */
void ht_release(HashTable *p_hash)
{
        int i;
        for (i = 0; i < HASH_TABLE_SIZE; i++) {
                while (p_hash->h[i].head != NULL)
                        l_pop_front(&p_hash->h[i]);
        }
        free(p_hash->h);
}

/*
  Оюутны мэдээллийг хэвлэх функц: `p`-ын зааж буй оюутны овог, нэр, ID-г хэвлэнэ.
 */
void student_print(FILE *fout, const Student *p)
{
        if (p == NULL)
                fprintf(fout, "xooson\n");
        else
                fprintf(fout, "%s %s %s\n", p->ovog, p->ner, p->id);
}
