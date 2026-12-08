#include "DS.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static Elm *new_elm(Student x)
{
        Elm *p = (Elm *)malloc(sizeof(Elm));
        if (p == NULL) {
                fprintf(stderr, "Memory allocation failed\n");
                exit(1);
        }
        p->x = x;
        p->next = NULL;
        return p;
}

/* p-ийн зааж буй List-д x утгыг төгсгөлд хийнэ */
void l_push_back(List *p, Student x)
{
        Elm *node = new_elm(x);
        if (p->head == NULL) {
                p->head = p->tail = node;
        } else {
                p->tail->next = node;
                p->tail = node;
        }
        p->len++;
}

/* p-ийн зааж буй List-д x утгыг эхэнд хийнэ
   Бүх элементүүд нэг нэг байрлал хойшилно.
 */
void l_push_front(List *p, Student x)
{
        Elm *node = new_elm(x);
        if (p->head == NULL) {
                p->head = p->tail = node;
        } else {
                node->next = p->head;
                p->head = node;
        }
        p->len++;
}

/*
  p-ийн зааж буй List-д x утгыг pos байрлалд хийнэ
  pos болон түүнээс хойшхи элементүүд нэг байрлал ухарна.
  Тухайн байрлал List-ийн сүүлийн индексээс их бол төгсгөлд орно.
 */
void l_insert(List *p, Student x, int pos)
{
        if (pos <= 0 || p->head == NULL) {
                l_push_front(p, x);
                return;
        }
        if (pos >= p->len) {
                l_push_back(p, x);
                return;
        }

        Elm *cur = p->head;
        int idx = 0;
        while (cur != NULL && idx < pos - 1) {
                cur = cur->next;
                idx++;
        }

        Elm *node = new_elm(x);
        node->next = cur->next;
        cur->next = node;
        p->len++;
}

/*
  p-ийн зааж буй List-н эхлэлээс гаргана.
  List-ийн бүх элементүүд нэг нэг байрлал урагшилна
 */
void l_pop_front(List *p)
{
        if (p->head == NULL)
                return;

        Elm *tmp = p->head;
        p->head = p->head->next;
        if (p->head == NULL)
                p->tail = NULL;
        free(tmp);
        p->len--;
}

/* p-ийн зааж буй List-н төгсгөлөөс гаргана */
void l_pop_back(List *p)
{
        if (p->head == NULL)
                return;

        if (p->head == p->tail) {
                free(p->head);
                p->head = p->tail = NULL;
                p->len = 0;
                return;
        }

        Elm *cur = p->head;
        while (cur->next != p->tail) {
                cur = cur->next;
        }
        free(p->tail);
        cur->next = NULL;
        p->tail = cur;
        p->len--;
}

/* p-ийн зааж буй List-н pos байрлалаас гаргана.
   pos болон түүнээс хойшхи элементүүд нэг байрлал урагшилна.
   pos байрлалаас гарах боломжгүй бол юу ч хийхгүй.
 */
void l_erase(List *p, int pos)
{
        if (p->head == NULL || pos < 0 || pos >= p->len)
                return;

        if (pos == 0) {
                l_pop_front(p);
                return;
        }
        if (pos == p->len - 1) {
                l_pop_back(p);
                return;
        }

        Elm *cur = p->head;
        int idx = 0;
        while (cur != NULL && idx < pos - 1) {
                cur = cur->next;
                idx++;
        }

        if (cur == NULL || cur->next == NULL)
                return;

        Elm *target = cur->next;
        cur->next = target->next;
        free(target);
        p->len--;
}

/*
  p-ийн зааж буй List-н утгуудыг хэвлэнэ.
  Хамгийн эхний элементээс эхлэн дарааллаар, нэг мөрөнд
  нэг л элемент хэвлэнэ.
 */
void l_print(List *p)
{
        Elm *cur = p->head;
        while (cur != NULL) {
                printf("%s %s %s\n", cur->x.ovog, cur->x.ner, cur->x.id);
                cur = cur->next;
        }
}

/*
  p-ийн зааж буй List-с id-тай оюутныг хайн олдсон хаягийг буцаана.
  Олдохгүй бол NULL хаяг буцаана.
 */
Elm *l_search(List *p, const char id[])
{
        Elm *cur = p->head;
        while (cur != NULL) {
                if (strcmp(cur->x.id, id) == 0)
                        return cur;
                cur = cur->next;
        }
        return NULL;
}
