#include "header.h"

int IsFileExist(char *fname)
{
    FILE *fp = fopen(fname, "r");
    if(!fp) 
    {
        return FILE_NOT_FOUND;
    }

    fseek(fp, 0, SEEK_END);
    if(ftell(fp) == 0)
    {
        fclose(fp);
        return FILE_EMPTY;
    }

    fclose(fp);
    return SUCCESS;
}

int insert_file(Flist **head, char *fname)
{
    Flist *temp = *head;
    while(temp)
    {
        if(!strcmp(temp->fname, fname))
        {
            return FILE_REPEATED;
        }
        temp = temp->link;
    }

    Flist *new = malloc(sizeof(Flist));
    strcpy(new->fname, fname);
    new->link = *head;
    *head = new;
    return SUCCESS;
}

int validate_filenames(char **argv, Flist **fhead)
{
    int i = 1, ret;
    while(argv[i] != NULL)
    {
        ret = IsFileExist(argv[i]);
        if(ret == FILE_NOT_FOUND)
        {
            printf("ERROR : File %s not found\n", argv[i]);
            return 0;
        }
        if(ret == FILE_EMPTY)
        {
            printf("ERROR : File %s is empty\n", argv[i]);
            return 0;
        }

        ret = insert_file(fhead, argv[i]);
        if(ret == FILE_REPEATED)
        {
            printf("ERROR : File %s is repeated\n", argv[i]);
            return 0;
        }

        printf("Successful: inserting file name : %s into file linked list\n", argv[i]);
        i++;
    }
    return 1;
}
