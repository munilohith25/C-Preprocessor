#include "header.h"
void hfile(FILE *fp,FILE *s2)
{
	char b[500],f[100],path[200];
	char *p,ch;
	int m=1;
	rewind(fp);
	while(fgets(b,500,fp))  //gets line by line
	{
	//	printf("hf=%s\n",b);
		p=b;
		while(*p==' ')
			p++;
		m=strncmp(p,"#include",8); //
		if(m==0)
		{
			p=p+8;
			while(*p==' ')
				p++;
			if(*p=='<'||*p=='"')
			{
				if(*p=='<')
				{
					ch='>';
				}
				else
				{
					ch='"';
				}
				p++;
			}
			//printf("*p=%s\n",p);
			while(*p==' ') //to skip space
				p++;

			char *k,*t;
			int i=0;

			while(*p!=ch)  //cpy upto >/" into f[i]
			{
				f[i]=*p;
				i++;
				p++;

			}
			f[i]='\0';

			printf("file=%s  ",f);
			k=path;
			if(ch=='>')
			{
				t="/usr/include/";
			}        //final now k=="/usr/include/"	/*file holds header name*/
			else if(ch=='"')
			{
				t="./";  //pwd 
			}
			while(*t)
			{
				*k=*t; //concat path+header name
				t++;
				k++;

			}

			 i=0;
			 while(f[i]!=0)
			 {
				 *k=f[i];
				 i++;
				 k++;
                         }

			*k='\0';   //path is k="/usr/include/stdio.h"
			printf("path=%s\n",path);
			/*header file inclusion */
			FILE *hf;
			hf=fopen(path,"r"); //  ./string.h


			char buf[200],*q;
			if(hf==0&& ch=='"') //if pwd not there the again srch in predefined path
			{
				//char buf[200],*q;
				q=buf;
				char *r="/usr/include/";

				while(*r)
				{
					*q=*r;
					q++;
					r++;
				}
				char *temp=f;
				while(*temp)
				{
					*q=*temp;
					temp++;
					q++;
				}
				*q='\0';
			
				printf("not avail in pwd: %s\n",buf);
				hf=fopen(buf,"r");
			}
			
				//hf=fopen(buf,"r");
			if(hf!=0) 
			{
				char temp[500];
				while(fgets(temp,500,hf)) //copy header file data into .i file
				{
					fputs(temp,s2);
				}
				fclose(hf);
			}

			//fputs(b, s2);
			continue; //to skip header in inclusion file
		}
		fputs(b,s2);  //to cpy remaining line as it is
	}
}

