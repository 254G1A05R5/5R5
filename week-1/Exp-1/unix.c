#include <stdio.h>
#include <dirent.h>
#include <string.h>

int main()
{
    DIR *d;
    struct dirent *dir;
    FILE *fp1, *fp2;
    char command[20], file1[50], file2[50];
    char word[50], line[200], ch;

    printf("Enter command: ");
    scanf("%s", command);

    if(strcmp(command, "ls") == 0)
    {
        d = opendir(".");
        if(d)
        {
            while((dir = readdir(d)) != NULL)
                printf("%s\n", dir->d_name);

            closedir(d);
        }
    }

    else if(strcmp(command, "cp") == 0)
    {
        printf("Enter source file: ");
        scanf("%s", file1);

        printf("Enter destination file: ");
        scanf("%s", file2);

        fp1 = fopen(file1, "r");
        fp2 = fopen(file2, "w");

        if(fp1 == NULL || fp2 == NULL)
            printf("File error");
        else
        {
            while((ch = fgetc(fp1)) != EOF)
                fputc(ch, fp2);

            printf("File copied successfully");

            fclose(fp1);
            fclose(fp2);
        }
    }

    else if(strcmp(command, "grep") == 0)
    {
        printf("Enter word: ");
        scanf("%s", word);

        printf("Enter file name: ");
        scanf("%s", file1);

        fp1 = fopen(file1, "r");

        if(fp1 == NULL)
            printf("File not found");
        else
        {
            while(fgets(line, sizeof(line), fp1))
            {
                if(strstr(line, word))
                    printf("%s", line);
            }

            fclose(fp1);
        }
    }

    else if(strcmp(command, "touch") == 0)
    {
        printf("Enter file name: ");
        scanf("%s", file1);

        fp1 = fopen(file1, "w");

        if(fp1 != NULL)
        {
            printf("File created successfully");
            fclose(fp1);
        }
        else
            printf("File creation failed");
    }

    else if(strcmp(command, "cat") == 0)
    {
        printf("Enter file name: ");
        scanf("%s", file1);

        fp1 = fopen(file1, "r");

        if(fp1 == NULL)
            printf("File not found");
        else
        {
            while((ch = fgetc(fp1)) != EOF)
                printf("%c", ch);

            fclose(fp1);
        }
    }

    else
        printf("Invalid command");

    return 0;
}