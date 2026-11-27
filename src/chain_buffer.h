#ifndef __CHAIN_BUFFER_H__
#define __CHAIN_BUFFER_H__

#include <stddef.h>
#include <stdlib.h>

#define KVS_BLOCK_SIZE 1024u

/* 一个链块，有效数据范围是 [begin, end)。 */
typedef struct kvs_block {
    struct kvs_block *next;
    size_t begin;               /* 下一个要读的位置 */
    size_t end;                 /* 下一个要写的位置 */
    char data[KVS_BLOCK_SIZE];
} kvs_block_t;

/* 每个客户端连接持有一份输入链。 */
typedef struct {
    kvs_block_t *head;
    kvs_block_t *tail;
    size_t pending;             /* 整条链尚未消费的字节数 */
} kvs_input_t;


/* 追加一个字节。成功返回 0，分配失败返回 -1。 */
int chain_append_byte(kvs_input_t *in, char ch);
int chain_consume_defer(kvs_input_t *in, size_t n, kvs_block_t **dead);
/* 从链头消费 n 字节，用完的块立即释放。 */
int chain_consume(kvs_input_t *in, size_t n);

#endif