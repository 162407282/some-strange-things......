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
        con:
        if(temp == EOF)break;
        count++;
        if(temp=='+'){
            int count = 1;
            while(1){
                temp = fgetc(fp);
                if(temp=='+')
                    count++;
                else{
                    if(count>1)
                        printf("p[pt]+=%d;\n",count);
                    else
                        printf("p[pt]++;\n");
                    goto con;
                }
            }
        }
        if(temp=='-'){
            int count = 1;
            while(1){
                temp = fgetc(fp);
                if(temp=='-')
                    count++;
                else{
                    if(count>1)
                        printf("p[pt]-=%d;\n",count);
                    else
                        printf("p[pt]--;\n");
                    goto con;
                }
            }
        }
        if(temp=='<'){
            int count = 1;
            while(1){
                temp = fgetc(fp);
                if(temp=='<')
                    count++;
                else{
                    if(count>1)
                        printf("pt-=%d;\n",count);
                    else
                        printf("pt--;\n");
                    break;
                }
            }
            if(pt<0)
                printf("指针越界@%d，这可能导致意外结果\n",count);
            goto con;
        }
        if(temp=='>'){
            int count = 1;
            while(1){
                temp = fgetc(fp);
                if(temp=='>')
                    count++;
                else{
                    if(count>1)
                        printf("pt+=%d;\n",count);
                    else
                        printf("pt++;\n");
                    break;
                }
            }
            if(pt>=size)
                printf("指针越界@%d，这可能导致意外结果\n",count);
            goto con;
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
