#include "header.h"

int create_database(Flist *fptr, Wlist **DB)
{
    printf("Successful: Creation of DATABASE for %s\n", fptr->fname);
    while (fptr)
    {
        scan_createDB(DB, fptr->fname);
        fptr = fptr->link;
    }
    return 1;
}

#include "header.h"

void scan_createDB(Wlist **DB, char *fname)
{
    FILE *fp = fopen(fname, "r");
    if (!fp) return;

    char word[50];

    while (fscanf(fp, "%s", word) != EOF)
    {
        int idx;

        if(isalpha(word[0]))
        {
            idx = tolower(word[0]) - 'a'; // a-z → 0-25
        }
        else
        {
            idx = (unsigned char)word[0]; //Non-alpha → ASCII value
        }

        Wlist *temp = DB[idx], *prev = NULL;
        
        while(temp && strcmp(temp->word, word) < 0)
        {
            prev = temp;
            temp = temp->link;
        }

        if(temp && strcmp(temp->word, word) == 0)
        {
            //Word exists: update file list
            Tlist *sub = temp->table_link;
            while (sub && strcmp(sub->fname, fname))
                sub = sub->link;

            if(!sub)
            {
                Tlist *newt = calloc(1, sizeof(Tlist));
                strcpy(newt->fname, fname);
                newt->word_count = 1;
                newt->link = temp->table_link;
                temp->table_link = newt;
                temp->file_count++;
            }
            else
            {
                sub->word_count++;
            }
        }
        else
        {
            //New main node
            Wlist *neww = calloc(1, sizeof(Wlist));
            strcpy(neww->word, word);
            neww->file_count = 1;

            Tlist *sub = calloc(1, sizeof(Tlist));
            strcpy(sub->fname, fname);
            sub->word_count = 1;

            neww->table_link = sub;

            if(!prev)
            {
                neww->link = DB[idx];
                DB[idx] = neww;
            }
            else
            {
                neww->link = prev->link;
                prev->link = neww;
            }
        }
    }
    fclose(fp);
}
