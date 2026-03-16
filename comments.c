#include "header.h"
void comments(FILE *fp,FILE *dest)
{
	int ch1,ch2;
	int m=0;

	while((ch1=fgetc(fp))!=EOF)
	{
		if(ch1=='/')
		{
			ch2=fgetc(fp);
			//	printf("ch1=%c,ch2=%c\n",ch1,ch2);
			if(ch2=='/')  //single
			{
				ch1=fgetc(fp);
				while((ch1=fgetc(fp))!='\n');//to ignore comm line
				
				//printf("ch1=%c,ch2=%c",ch1,ch2);
				fprintf(dest,"\n"); //putting '\n' at end of each line in dest file
				continue;
			}

			if(ch2=='*')   //multi
			{
				m=1;
				continue;
			}
			fprintf(dest,"%c",ch1);
			fprintf(dest,"%c",ch2);
			continue;
		}

		if(m==1) //
		{
			if(ch1=='*')
			{
				ch2=fgetc(fp);
				printf("ch1=%c,ch2=%c\n",ch1,ch2);
				if(ch2=='/')
				{
					m=0;//reset for next line
				}
				//   continue;

			}
			continue;
		}
		fprintf(dest,"%c", ch1);//put each char in file
	}
}
#if 0

"This function removes single-line and multi-line comments from a C source file. I read the file character-by-character using fgetc(). When I detect //, I skip characters until newline. When I detect /*, I set a flag and ignore characters until */ is found. All non-comment characters are written to the destination file."

#endif
