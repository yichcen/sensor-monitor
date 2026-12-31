#include <stddef.h>    
#include "ring_buffer.h"

void rb_init(RingBuffer *rb)
{
    if (rb == NULL) return;
    rb->count = 0;
    rb->read_idx = 0;
    rb->write_idx = 0;
}

int rb_push(RingBuffer *rb, double value)
{
    if (rb == NULL || rb->count == RB_CAP) return 0;
    rb->data[rb->write_idx] = value;
    rb->write_idx =(rb->write_idx + 1) % RB_CAP;
    rb->count++;
    return 1;
}

int rb_pop(RingBuffer *rb, double *out )
{
    if (rb == NULL || out == NULL || rb->count == 0) return 0;
    *out = rb->data[rb->read_idx];
    rb->read_idx =(rb->read_idx + 1) % RB_CAP;
    rb->count--;
    return 1;
}

int rb_peak(const RingBuffer *rb,double *out)
{
    if (rb == NULL || out == NULL || rb->count == 0) return 0;
    *out = rb->data[rb->read_idx];
    return 1;
}

int rb_is_empty(const RingBuffer *rb)
{
    if (rb == NULL) return 0;
    if (rb->count == 0) return 1;    
    return 0; 
}

int rb_is_full(const RingBuffer *rb)
{
    if (rb == NULL) return 0;    
    if (rb->count == RB_CAP) return 1;
    return 0;  
}