/*
 * @Description: 
 * @Author: xiaenming
 * @Date: 2025-12-12 16:35:03
 * @LastEditTime: 2025-12-12 16:38:13
 * @LastEditors: xiaenming
 */
#ifndef _MSG_H_
#define _MSG_H_

#include "comdef.h"
#include <stdbool.h>

typedef struct msg_obj_t
{
    void (*handle)(void *msg);
    struct msg_obj_t *next;
} msg_obj_t;

typedef struct msg_item_t
{
    const char *name;
    struct msg_obj_t *msg_obj;
    struct msg_item_t *next;
} msg_item_t;


void msg_create(const char *name, msg_item_t *item);
void msg_publish(const char *name, void *msg);
void msg_subscribe(const char *name, msg_obj_t *obj);

#endif