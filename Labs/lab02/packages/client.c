#include <stdio.h>
#include <stdlib.h>

#ifdef DYNAMIC
#include <dlfcn.h>
#else
#include "collatz.h"
#endif

int test(){
    int test_size = 5;
    int sizes[] = {2,105,7,12,22};
    int start[] = {4,31,20,17,77};
    int results[] = {2,0,7,12,22};
    int passed = 0;

    #ifdef DYNAMIC
    void *handle = dlopen("./lib/libcollatz.so", RTLD_LAZY);

    if (!handle) {
        perror("Error with dinamic library1");
        return 2;
    }

    int (*test_collatz_convergence)();
    test_collatz_convergence = (int (*)())dlsym(handle,"test_collatz_convergence");
    if(dlerror() != NULL){
        perror("Error with dinamic library2");
        return 2;
    }
    #endif

    for(int i=0; i<test_size; i++){
        int *T=malloc(sizeof(int)*sizes[i]);

        int result_inner = test_collatz_convergence(start[i], sizes[i], T);

        printf("Test of number %i result: ",start[i]);
        if(result_inner==results[i]){
            passed+=1;
            printf("POSITIVE\n");
            if(results[i]!=0){
                printf("N. of steps: %i\nSteps:", result_inner);
                for(int i=0; i<result_inner;i++){
                    printf(" %i",T[i]);
                }
            }
            else{
                printf("1 not reached in %i steps", sizes[i]);
            }
            printf("\n");
        }
        else{
            printf("NEGATIVE\n");
        }
        printf("----------------------------------\n");
    }
    printf("Passed %i/%i tests\n",passed,test_size);

    #ifdef DYNAMIC
    dlclose(handle);
    #endif
    
    if(test_size==passed){
        return 0; //Standart return
    }
    return 1; //Some tests with wrong results

}

int main(){
    int res=test();
    if(res!=0){
        return 1;
    }
    return 0;
}