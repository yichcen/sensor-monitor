#include <stdio.h>
#include "ring_buffer.h"


static void run_boundary_tests(void)
{
    RingBuffer rb;
    rb_init(&rb);

    double out = 0.0;
    if (rb_pop(&rb,&out) == 0)
    {
        printf("成功拦截空buffer！\n");
    }else 
    {
        printf("拦截空buffer失败！\n");
        return;
    }

    for (int i = 1; i <= RB_CAP; i++)
    {
        if (rb_push(&rb, (double)i) == 0)
        {
            printf("未成功写入%.1f！\n",(double)i);
            return;
        }
        printf("成功写入%.1f！\n",(double)i);
    }

    if (rb_push(&rb, 9.0) == 0)
    {
        printf("缓冲区已满，成功拦截！\n");
    }else
    {
        printf("拦截失败！\n");
        return;        
    }
    
    rb_pop(&rb,&out);
    rb_pop(&rb,&out);

    rb_push(&rb, 9.0);
    rb_push(&rb, 10.0);

    while (!rb_is_empty(&rb))
    {
        rb_pop(&rb,&out);
        printf("取出%.1f\n",out);
    }
    printf("缓冲区已清空\n");
}

static void flush_batch(RingBuffer *rb, int batch_id)
{
    double out = 0.0;
    double sum = 0.0;
    int cnt = 0;

    while (rb_pop(rb, &out))
    {
        sum += out;
        cnt++;
    }
    if (cnt > 0)
    {
        printf("批次 %d：处理 %d 条数据，平均值 = %.2f\n",batch_id,cnt,sum/cnt);
    }   
}

static void process_file(const char *path)
{
    FILE *file = fopen(path, "r");
    if (file == NULL)
    {
        printf("文件读取失败\n");
        return;
    }

    RingBuffer rb;
    rb_init(&rb);

    double val = 0.0;
    int batch_id = 0;

    while (fscanf(file, "%lf",&val) == 1)
    {
        if (rb_push(&rb,val))
        {
            printf("%.1f成功写入缓冲区\n",val);
        }
        if (rb_is_full(&rb))
        {
            batch_id++;
            flush_batch(&rb,batch_id);
        }  
    }

    if (!rb_is_empty(&rb))
    {
        batch_id++;
        flush_batch(&rb,batch_id);
    }

    fclose(file); 
}

int main(int argc, char *argv[])
{
    const char *path = (argc == 2) ? argv[1] : "data/samples.txt";  
    run_boundary_tests();    
    process_file(path);
}
