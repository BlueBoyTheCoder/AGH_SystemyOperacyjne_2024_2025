#include <stdio.h>
#include <unistd.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>

int controlsum(char * in_dir, char * out_dir, char * name){
    char c='a';
    int we,wy, control_sum_before=0, control_sum_after=0;
    we=open(in_dir, O_RDONLY);
    wy=open(out_dir,O_RDONLY);
    int eof;
    eof=1;
    while(eof!=0){
        eof = read(we,&c,1);
        control_sum_before+=(int)c;
    }
    eof=1;
    while(eof!=0){
        eof = read(wy,&c,1);
        control_sum_after+=(int)c;
    }

    printf("CONTROL SUM OF '%s' BEFORE: %i\nCONTROL SUM OF '%s' AFTER: %i\n", name, control_sum_before, name, control_sum_after);
    if(control_sum_before!=control_sum_after){
        printf("SOMETHING WENT WRONG!\n");
    }
    else{
        printf("OK\n");
    }

    close(we);
    close(wy);

    return 0;
}

int controlsum_all(char * in_dir, char * out_dir){
    struct dirent *directory_files;
    DIR *directory;

    if ((directory = opendir(in_dir)) == NULL)
    {
        fprintf(stderr, "Can't open %s\n", in_dir);
        return 1;
    }

    while ((directory_files = readdir(directory)) != NULL)
    {
        if(strlen(directory_files->d_name)<4){
            continue;
        }
        char txt[5];
        memcpy( txt, &directory_files->d_name[strlen(directory_files->d_name)]-4, 4);
        txt[4] = '\0';
        if(directory_files->d_name[0]=='.' || strcmp(txt,".txt")!=0){
            continue;
        }
        char* new_in_dir = malloc(strlen(directory_files->d_name)+strlen(in_dir));
        strcpy(new_in_dir, in_dir);
        strcat(new_in_dir, directory_files->d_name);

        char* new_out_dir = malloc(strlen(directory_files->d_name)+strlen(out_dir));
        strcpy(new_out_dir, out_dir);
        strcat(new_out_dir, directory_files->d_name);

        controlsum(new_in_dir, new_out_dir, directory_files->d_name);
    }

    closedir(directory);

    return 0;
}

int main(int argc, char *argv[]){
    if(argc != 3){
        fprintf(stderr, "Number of args %i, when should be 2\n", argc);
        return 1;
    }
    controlsum_all(argv[1], argv[2]);

    return 0;
}