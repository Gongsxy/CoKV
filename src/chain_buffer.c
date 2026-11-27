
#include "chain_buffer.h"


int chain_append_byte(kvs_input_t *in, char ch){
    kvs_block_t *tail = in->tail;

    /* 第一块，或者当前尾块已经写满。 */
    if (tail == NULL || tail->end == sizeof(tail->data)) {
        kvs_block_t *new_block = malloc(sizeof *new_block);
        if (new_block == NULL) return -1;

        new_block->begin = 0;
        new_block->end = 0;
        new_block->next = NULL;

        if (tail == NULL)
            in->head = new_block;
        else
            tail->next = new_block;

        in->tail = new_block;
        tail = new_block;
    }

    /* 把收到的字节写到尾块的下一个空位置。 */

    tail->data[tail->end] = ch;
    tail->end++;
    in->pending++;

    return 0;
}

int chain_consume_defer(kvs_input_t *in, size_t n, kvs_block_t **dead) {
    if (in == NULL || n > in->pending) return -1;

    while (n > 0) {
        kvs_block_t *head = in->head;

        if (head == NULL) return -1;
        if (head->begin > head->end) return -1; 

        size_t available = head->end - head->begin;

        if (n < available) {
            head->begin += n;
            in->pending -= n;
            return 0;
        }

        n -= available;
        in->pending -= available;
        in->head = head->next;
        if (in->tail == head) in->tail = NULL;
        head->next = *dead;          /* 摘下来，不 free */
        *dead = head;
    }

    if (in->head == NULL) in->tail = NULL;

    return 0;
}

int chain_consume(kvs_input_t *in, size_t n){
    kvs_block_t *dead = NULL;
    if (chain_consume_defer(in, n, &dead) < 0) return -1;
    while (dead) { kvs_block_t *next = dead->next; free(dead); dead = next; }
    return 0;
}
