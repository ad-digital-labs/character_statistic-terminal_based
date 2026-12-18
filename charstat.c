#define P_OK 0
#define P_ERR_NO_ARGS -5
#define P_ERR_RANGE -10
#define P_ERR_NULL -20
#define P_ERR_EOF -50

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int chars[256] = {0};
int char_count=0;

char file_name[256] = {0};

int init()
{
    for (int i = 0; i < 256; i++)
    {
        chars[i] = 0;
    };

    return P_OK;
};


int process()
{
    int res;

    char cscan;


    FILE *fp;

    if( fp = fopen(file_name, "r") )
    {

        while( (cscan = fgetc(fp)) != EOF )
        {
            chars[(int)cscan]=chars[(int)cscan]+1;
            char_count++;
        };

        fclose(fp);

        res = P_OK;
    }
    else
    {
        res = P_ERR_EOF;
    };



    return res;

};


int print_err(int err_code)
{
    switch(err_code)
    {
        case P_ERR_NO_ARGS:
            printf("Pls. provide plain text file in ARG.\n");
            break;
        case P_ERR_NULL:
            printf("Error: Null pointer or invalid argument.\n");
            break;
        case P_ERR_RANGE:
            printf("Error: Value out of range.\n");
            break;
        case P_ERR_EOF:
            printf("Error: End of file reached or file not found.\n");
            break;
        default:
            printf("Error: Unknown error code %d.\n", err_code);
            break;
    };

    return err_code;
};



int main(int argc, char *argv[])
{
    int res;

    if(argc == 2)
    {
        strcpy(file_name, argv[1]);

        printf("Processing file: %s\n", file_name);

        res = init();

        if( ( res=process() ) == P_OK )
        {
            printf("Character statistics:\n");
            for (int i = 0; i < 256; i++)
            {
                if(chars[i] > 0)
                {
                    printf("Character '%c' (ASCII %d): %d occurrences\n", i, i, chars[i]);
                };
            };

            printf("Total characters processed: %d\n", char_count);
        }
        else
        {
            print_err(res);
        };


    }
    else
    {
        print_err(P_ERR_NO_ARGS);
        res = P_ERR_NO_ARGS;
    };



    return 0;

};
