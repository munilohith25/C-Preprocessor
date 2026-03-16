#include"header.h" 
#include<stdio.h>
#include<stdlib.h>
 FILE *fp;
 FILE *comm;
 FILE *hf;
 FILE *mac;
int main(int argc,char **argv)
{
        if(argc<2)
        {
                printf("usage: ./a.out file.c\n");
                return 0;
        }
        char *p,*q,s[50];
        q=s;
        p=argv[1];
        //printf("src:%s\n",p);
        //printf("ch:%c\n",*p);
        while(*p!='.' &&*p)
        {
                *q=*p;
                q++;
                p++;
        }
        strcat(s,".i");
        printf("final:%s\n",s);
        fp=fopen(argv[1],"r");
        if(fp==0)
        {
                printf("file not found\n");
                return 0;
        //printf("----------------------------\n");
        }
        comm=fopen("1.i","w+");

        hf=fopen("2.i","w+");

        mac=fopen(s,"w+");

        comments(fp,comm);//passing file pointers//comments
        rewind(comm);

        hfile(comm,hf);//header file inclusion
        rewind(hf);

        macro(hf,mac);


        fclose(fp);
        fclose(comm);
        fclose(hf);
        fclose(mac);
}
