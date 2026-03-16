/*macro replacement*/
#include"header.h"
//#define name 1234
int c=0;
void macro(FILE *fp,FILE *s3)
{
         char *p;
        rewind(fp);
        char line[500];
	
        while(fgets(line,500,fp))
        {
		p=line;
		while(*p==' ')
			p++;

                if(strncmp(line,"#define",7)==0)
                        c++;
        }

        //printf("c=%d",c);

        int k=0;
        char **a;//macro name
        char **b;//macro exp
        a=malloc((sizeof(char *)*c));
        b=malloc((sizeof(char *)*c));

        rewind(fp);

        while(fgets(line,500,fp))
        {
        char name[200],exp[200];
                //printf("line=%s\n",line);
                a[k]=malloc((sizeof(char))* 100);
                b[k]=malloc((sizeof(char))*100);

                int i=0,m=1,j=0;
                p=line;
		while(*p==' ')
			p++;
                m=strncmp(p,"#define",7);
                if(m==0)
                {
                        p=p+7;
                        while(*p==' ')
                                p++;

                        while(*p!=' ')
                        {
                                name[i]=*p;
                                i++;
                                p++;

                        }
                        name[i]='\0';
                        while(*p==' ')
                                p++;

                        while(*p!='\n'&& *p &&*p!=' ')
                        {
                                exp[j]=*p;
                                p++;
                                j++;
                        }
                        exp[j]='\0';
                        strcpy(a[k],name);
                        strcpy(b[k],exp);
                        k++;
                //printf("name=%s\n",name);
                //printf("exp=%s\n",exp);

                }
        }
        rewind(fp);
        //replace
        while(fgets(line,sizeof(line),fp))
        {
                int i,l;
                char *x,*d;
		d=line;
		while(*d==' ')
			d++;
                if(strncmp(d,"#define",7)==0)
                        continue;
                for(i=0;i<k;i++)
                {
                        x=strstr(line,a[i]);
                        while(x!=0)
                        {
                                //printf("x=%s\n",x);
                                //printf("line=%s\n",line);
                                char t[500];
                                 l=x-line;

                                if(strcmp(a[i], b[i])==0)
                                        break;

                                t[0]='\0';

                                strncat(t,line,l);
                                //printf("bef t=%s\n",t);
                                strcat(t,b[i]);
                                strcat(t,x+strlen(a[i]));

                                if(strcmp(line,t)==0)
                                         break;
                                //printf("af t=%s\n",t);
                                strcpy(line,t);
                                x=strstr(line,a[i]);  //again checking for reamining replacement
                        }
                }
        fputs(line,s3);
        }

}
