#include <stdbool.h>
#include <stdlib.h>
#include <input.h>
#include <stdio.h>


bool parseInt(const char *text, int *result)
{
    char *end;
    long number = strtol(text, &end, 10);

    if(end != text   &&    (*end  == '\0' || *end == '\n'))
    {
        *result = (int)number;
        return true;
    }
    return false;

}

int readInt(const char *question)
{
    char line[64];
    int n;

    while (1)
    {
        printf("%s", question);

        if (fgets(line, sizeof line, stdin) == NULL)
        {
            return 0;
        }

        else if((parseInt(line, &n)) == true)
        {
            return n;
        }

        else
        {
            printf("That is not a number.\n");
        }
    }
}


bool readYesNo(const char *question)
{
    char line[64];
    while(1)
    {
        printf("%s", question);

        if (fgets(line, sizeof line, stdin) == NULL)
        {
            return false;
        }

        else if(line[0] == 'y' ||  line[0] == 'Y')
        {
            return true;
        }

        else if(line[0] == 'n'  ||  line[0] == 'N')
        {
            return false;
        }

        else    
        {
            printf("Answer with y or n.\n");
        }
    }
}





int readChoice(const char *question, int min, int max)
{
    while(1)
    {
        int n = readInt(question);

        if(n >= min && n <= max)
        {
            return n;
        }

        else    
        {
            printf("Choose a number between %d and %d.\n", min, max);        
        }
    }
}
