#include<stdio.h>
#include<stdlib.h>

#define size 30000

int main(){
    FILE *fp = fopen("bfcode.txt","r");
    if(!fp){
        printf("文件打开失败\n");
        return  0;
    }
    printf("#include<stdio.h>\n#include<stdlib.h>\n\n#define size %d\n\nint main(){\n",size);
    printf("    unsigned char *p = (unsigned char *)calloc(size,sizeof(unsigned char));\n    int pt = 0;\n");
    char temp = 0;
    long long count = 0;
    long long pt = 0;
    while(temp != EOF){
        temp = fgetc(fp);
        if(temp == EOF)break;
        count++;
        if(temp=='+'){
            printf("p[pt]++;\n");
            continue;
        }
        if(temp=='-'){
            printf("p[pt]--;\n");
            continue;
        }
        if(temp=='<'){
            printf("pt--;\n");
            pt--;
            if(pt<0)
                printf("指针越界@%d，这可能导致意外结果\n",count);
            continue;
        }
        if(temp=='>'){
            printf("pt++;\n");
            pt++;
            if(pt>=size)
                printf("指针越界@%d，这可能导致意外结果\n",count);
            continue;
        }
        if(temp==','){
            printf("scanf(\"%%c\",p+pt);\n");
            continue;
        }
        if(temp=='.'){
            printf("putchar(p[pt]);\n");
            continue;
        }
        if(temp=='['){
            printf("while(p[pt]){\n");
            continue;
        }
        if(temp==']'){
            printf("}\n");
        }
    }
    printf("}");
}
