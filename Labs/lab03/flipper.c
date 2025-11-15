#include <stdio.h>
#include <unistd.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>

#define LINE_MAX_SIZE 256

int flipper(char * in_dir, char * out_dir){
    char c='a';
    char line[LINE_MAX_SIZE];
    int we,wy;
    we=open(in_dir, O_RDONLY);
    wy=open(out_dir,O_WRONLY|O_CREAT,S_IRUSR|S_IWUSR);
    int eof=1;
    while(eof!=0){
        int iterator=0;
        while(c!='\n' && eof!=0)
        {
            eof = read(we,&c,1);
            line[iterator]=c;
            iterator+=1;
        }
        for(int i=0; i<(iterator)/2; i++){
            char save=line[i];
            line[i]=line[iterator-i-2];
            line[iterator-i-2]=save;
        }
        write(wy,line,iterator-1);
        if(c=='\n'){
            write(wy,&c,1);
            c='a';
        }
    }

    close(we);
    close(wy);

    return 0;
}

int flip_all(char * in_dir, char * out_dir){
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

        flipper(new_in_dir, new_out_dir);
    }

    closedir(directory);

    return 0;
}

int main(int argc, char *argv[]){
    if(argc != 3){
        fprintf(stderr, "Number of args %i, when should be 2\n", argc);
        return 1;
    }
    flip_all(argv[1], argv[2]);

    return 0;
}