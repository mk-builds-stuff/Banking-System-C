#include "header.h"

int validateInput(const char *input, FieldType field)
{
    if(input == NULL || input[0] == '\0')
        return 0;

    int len = strlen(input);

    switch(field)
    {
        case FIELD_NAME:
        {
                int hasLetter = 0;

    			for(int i=0; i<len; i++){
        			if(isalpha((unsigned char)input[i]))
            		hasLetter = 1;

        		if(!isalpha((unsigned char)input[i]) &&
						input[i]!=' ' && input[i]!='.' &&
						input[i]!='-' && input[i]!='\'')
            		return 0;
    			}

    			return hasLetter;
        }

        case FIELD_ADDRESS:
        {
            for(int i=0; i<len; i++)
                if(!isspace((unsigned char)input[i]))
                    return 1;

            return 0;
        }

        case FIELD_PHONE:
        {
            if(len != 10 || input[0]<'6' || input[0]>'9')
                return 0;

            for(int i=0; i<len; i++)
                if(!isdigit((unsigned char)input[i]))
                    return 0;

            return 1;
        }

        case FIELD_EMAIL:
        {
            char *at = strchr(input,'@');

            if(at == NULL || at == input || strchr(at+1,'@') != NULL)
                return 0;

            const char *domains[] =
            {
                "gmail.com", "yahoo.in",
                "outlook.com", "hotmail.com", "live.com"
            };

            for(int i=0; i<5; i++)
            {
                if(strlen(at+1) != strlen(domains[i]))
                    continue;

                int j;
                for(j=0; at[1+j]!='\0'; j++)
                    if(tolower((unsigned char)at[1+j]) != domains[i][j])
                        break;

                if(at[1+j]=='\0')
                    return 1;
            }

            return 0;
        }

        case FIELD_DOB:
        {
            int d,m,y;

            if(len != 10 || input[2]!='/' || input[5]!='/')
                return 0;

            for(int i=0; i<len; i++)
                if(i!=2 && i!=5 && !isdigit((unsigned char)input[i]))
                    return 0;

            sscanf(input,"%2d/%2d/%4d",&d,&m,&y);

            if(y<1900 || m<1 || m>12)
                return 0;

            int days[]={31,28,31,30,31,30,31,31,30,31,30,31};

            if(y%400==0 || (y%4==0 && y%100!=0))
                days[1]=29;

            if(d<1 || d>days[m-1])
                return 0;

            time_t now=time(NULL);
            struct tm *today=localtime(&now);

            if(today == NULL)
                return 0;

            int cy=today->tm_year+1900;
            int cm=today->tm_mon+1;
            int cd=today->tm_mday;

            if(y>cy || (y==cy && m>cm) ||
               (y==cy && m==cm && d>cd))
                return 0;

            return 1;
        }

        case FIELD_PIN:
        {
            if(len != 4)
                return 0;

            for(int i=0; i<len; i++)
                if(!isdigit((unsigned char)input[i]))
                    return 0;

            return 1;
        }

        default:
            return 0;
    }
}
