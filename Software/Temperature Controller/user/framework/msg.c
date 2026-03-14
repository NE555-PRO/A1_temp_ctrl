#include "msg.h"

#include "module.h"
#include <stddef.h>

static msg_item_t *msg_head = NULL;

void msg_create(const char *name, msg_item_t *item)
{
    item->name = name;
    if (msg_head == NULL)
        msg_head = item;
    else
    {
        msg_item_t *it = msg_head;
        while (it->next)
            it = it->next;
        it->next = item;
    }
}

/* 发布消息 */
void msg_publish(const char *name, void *msg)
{
    msg_item_t *it = msg_head;
    while (it)
    {
        if (strcmp(it->name, name) == 0)
        {
            msg_obj_t *obj = it->msg_obj;
            while (obj)
            {
                if (obj->handle)
                    obj->handle(msg);
                obj = obj->next;
            }
            break;
        }
        it = it->next;
    }
}

/* 订阅消息 */
void msg_subscribe(const char *name, msg_obj_t *obj)
{
    msg_item_t *it = msg_head;
    while (it)
    {
        if (strcmp(it->name, name) == 0)
        {
            if (it->msg_obj == NULL)
            {
                it->msg_obj = obj;
            }
            else
            {
                msg_obj_t *o = it->msg_obj;
                while (o->next)
                    o = o->next;
                o->next = obj;
            }
            break;
        }
        it = it->next;
    }
}

msg_item_t test_obj;
msg_item_t test_obj2;

void test_handler_func(void *msg)
{
    //printf("msg1: %s\r\n", (char *)msg);
}
void test_handler_func2(void *msg)
{
    //printf("msg2: %s\r\n", (char *)msg);
}

msg_obj_t test_handler = {
    .handle = test_handler_func,
    .next = NULL,
};
msg_obj_t test_handler2 = {
    .handle = test_handler_func2,
    .next = NULL,
};
void test(void)
{
    msg_create("test_msg", &test_obj);
    msg_create("test_msg2", &test_obj2);

    msg_subscribe("test_msg", &test_handler);
    msg_subscribe("test_msg", &test_handler2);
    msg_subscribe("test_msg2", &test_handler2);
    msg_publish("test_msg", "1231321");
    msg_publish("test_msg2", "1231321");
}

//__module_initialize("test", test, "1");
