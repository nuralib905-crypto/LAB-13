#include "DS.h"

/* p-ийн зааж буй List-д x утгыг төгсгөлд хийнэ */
void l_push_back(List *p, int x)
{
	/* Энд оруулах үйлдлийг хийнэ үү */
        Elm *node = (Elm *)malloc(sizeof(Elm));
        if (node == NULL)
                return;
        node->x = x;
        node->next = NULL;

        if (p->tail == NULL) {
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
void l_push_front(List *p, int x)
{
	/* Энд оруулах үйлдлийг хийнэ үү */
        Elm *node = (Elm *)malloc(sizeof(Elm));
        if (node == NULL)
                return;
        node->x = x;
        node->next = p->head;
        p->head = node;

        if (p->tail == NULL)
                p->tail = node;
        p->len++;
}

/*
  p-ийн зааж буй List-д x утгыг pos байрлалд хийнэ
  pos болон түүнээс хойшхи элементүүд нэг байрлал ухарна.
  Тухайн байрлал List-ийн сүүлийн индексээс их бол төгсгөлд орно.
 */
void l_insert(List *p, int x, int pos)
{
	/* Энд оруулах үйлдлийг хийнэ үү */
        if (pos <= 0) {
                l_push_front(p, x);
                return;
        }
        if (pos >= p->len) {
                l_push_back(p, x);
                return;
        }

        Elm *cur = p->head;
        int i;
        for (i = 0; i < pos - 1; i++)
                cur = cur->next;

        Elm *node = (Elm *)malloc(sizeof(Elm));
        if (node == NULL)
                return;
        node->x = x;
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
	/* Энд гаргах үйлдлийг хийнэ үү */
        if (p->head == NULL)
                return;

        Elm *node = p->head;
        p->head = node->next;
        free(node);
        p->len--;
        if (p->head == NULL)
                p->tail = NULL;
}

/* p-ийн зааж буй List-н төгсгөлөөс гаргана */
void l_pop_back(List *p)
{
	/* Энд гаргах үйлдлийг хийнэ үү */
        if (p->head == NULL)
                return;
        if (p->head == p->tail) {
                free(p->head);
                p->head = p->tail = NULL;
                p->len = 0;
                return;
        }

        Elm *cur = p->head;
        while (cur->next != p->tail)
                cur = cur->next;
        free(p->tail);
        p->tail = cur;
        p->tail->next = NULL;
        p->len--;
}

/* p-ийн зааж буй List-н pos байрлалаас гаргана.
   pos болон түүнээс хойшхи элементүүд нэг байрлал урагшилна.
   pos байрлалаас гарах боломжгүй бол юу ч хийхгүй.
 */
void l_erase(List *p, int pos)
{
	/* Энд гаргах үйлдлийг хийнэ үү */
        if (pos < 0 || pos >= p->len)
                return;
        if (pos == 0) {
                l_pop_front(p);
                return;
        }

        Elm *cur = p->head;
        int i;
        for (i = 0; i < pos - 1; i++)
                cur = cur->next;

        Elm *node = cur->next;
        cur->next = node->next;
        if (node == p->tail)
                p->tail = cur;
        free(node);
        p->len--;
}

/*
  p-ийн зааж буй List-н утгуудыг хэвлэнэ.
  Хамгийн эхний элементээс эхлэн дарааллаар, нэг мөрөнд
  нэг л элемент хэвлэнэ.
 */
void l_print(List *p)
{
        /* Энд хэвлэх үйлдлийг хийнэ үү */
        Elm *cur;
        for (cur = p->head; cur != NULL; cur = cur->next)
                printf("%d\n", cur->x);
}

/*
  p-ийн зааж буй List-с x тоог хайн олдсон хаягийг буцаана.
  Олдохгүй бол NULL хаяг буцаана.
 */
Elm *l_search(List *p, int x)
{
        Elm *cur;
        for (cur = p->head; cur != NULL; cur = cur->next) {
                if (cur->x == x)
                        return cur;
        }
        return NULL;
}
