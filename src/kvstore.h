#define _GNU_SOURCE

#ifndef __KVSTORE_H__
#define __KVSTORE_H__

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <liburing.h>

#include <arpa/inet.h>
#include <unistd.h>
#include <sys/mman.h>		

#include <pthread.h>

#include "load_conf.h"
#include "rdma.h"
#include "../NtyCo/core/nty_coroutine.h"
#include "../storage/alloc_conf.h"
#include "build_conf.h"
#include "chain_buffer.h"


#if USE_JEMALLOC
#include <jemalloc/jemalloc.h>
#endif


#define KVS_MAX_VALUE   (512u * 1024u * 1024u) 
#define KVS_MAX_FRAME   (KVS_MAX_VALUE + 64u * 1024u)
#define KVS_RET_DROP    -3
#define KVS_MAX_FORWARD_QUEUE  (2u * KVS_MAX_FRAME + 64u * 1024u)
#define KVS_RECV_CHUNK 1024u

extern int g_repl_collect;

typedef struct {
    kvs_input_t input;     /* 这个 fd 的输入链 */
    char *resp;            /* 临时回复缓冲区 */
    size_t resp_cap;       /* 临时回复缓冲区的容量 */
} kvs_conn_ctx_t;

extern kvs_conn_ctx_t kvs_ctx[1024];

void kvs_conn_ctx_free(int fd);
int kvs_protocol(int fd, char **response, size_t *response_size);


int ntyco_start(Config *server_cfg, __g_rdma *g_m_rdma);

void check_bgsave_done(void);
int bgsave_start(int for_repl);
int bgsave_running(void);
unsigned bgsave_gen(void);
int bgsave_last_ok(void);


#endif