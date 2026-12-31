#ifndef RING_BUFFER_H
#define RING_BUFFER_H

#define RB_CAP 8

typedef struct 
{
    double data[RB_CAP];
    int read_idx;
    int write_idx;
    int count;
}RingBuffer;

void rb_init(RingBuffer *rb);
int rb_push(RingBuffer *rb, double value);
int rb_pop(RingBuffer *rb, double *out );
int rb_peak(const RingBuffer *rb,double *out);
int rb_is_empty(const RingBuffer *rb);
int rb_is_full(const RingBuffer *rb);

#endif