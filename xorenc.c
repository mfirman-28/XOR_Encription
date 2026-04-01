#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <stdint.h>

FILE* entradaFichero(char nameIn[99+1]);
FILE* salidaFichero(char nameOut[99+1]);

void procesar_fichero(FILE *entrada, FILE *salida, unsigned char clave);

int main(){

    FILE *f_in, *f_out;

    char nameIn[99+1];
    char nameOut[99+6+1];
    unsigned char clave;
    int tempclave;

    int opc = 3;

    printf(" <=== Bienvenido al XOR Encryption ===> \n");
    printf("Sistema de Cifrado Corporativo \n\n");

    while(opc != 0){
        printf("Dime si quieres cifrar (1) , descifrar (2) o salir (0)\n");
        scanf("%d", &opc); // comprobar que sean numeros
        getchar();

        if(opc == 1){

            printf("Introduce el nombre del archivo que se va a cifrar\n");
            fgets(nameIn, sizeof(nameIn),stdin);
            nameIn[strcspn(nameIn, "\n")] = 0; // Busca el \n y lo mata con un 0
            strcpy(nameOut, nameIn);
            strcat(nameOut, ".coded");

            printf("Introduce una clave numerica para cifrarlo\n");
            scanf("%d", &tempclave); // comprobar que sean numeros
            getchar();
            clave = (unsigned char)tempclave;

            f_in = entradaFichero(nameIn);
            if(f_in == NULL) continue;

            f_out = salidaFichero(nameOut);
            if (f_out == NULL) {
                fclose(f_in);
                continue;
            }

            procesar_fichero(f_in,f_out,clave);

            fclose(f_in);
            fclose(f_out);
        }

        if(opc == 2){

            printf("Introduce el nombre del archivo que se va a descifrar\n");
            fgets(nameOut, sizeof(nameOut),stdin);
            nameOut[strcspn(nameOut, "\n")] = 0; // Busca el \n y lo mata con un 0

            int len = strlen(nameOut) - 6;
            if (len <= 0) {
                printf("Error: Nombre invalido.\n");
                continue;
            }
            
            strncpy(nameIn, nameOut, len);
            nameIn[len] = '\0';

            printf("Introduce la clave numerica para descifrarlo\n");
            scanf("%d", &tempclave); // comprobar que sean numeros
            getchar();
            clave = (unsigned char)tempclave;

            f_in = entradaFichero(nameOut);
            if(f_in == NULL) continue;

            f_out = salidaFichero(nameIn);
            if (f_out == NULL) {
                fclose(f_in);
                continue;
            }

            procesar_fichero(f_in,f_out,clave);

            fclose(f_in);
            fclose(f_out);
        }  
    }
    return 0;
}

FILE* entradaFichero(char nameIn[99+1]){
    FILE* f_in = fopen(nameIn, "rb");
    if(f_in == NULL){
        perror("Erroro al abrir fichero");
        return 0;
    }
    return f_in;
}

FILE* salidaFichero(char nameOut[99+1]){
    FILE* f_out = fopen(nameOut, "wb");
    if(f_out == NULL){
        perror("Erroro al abrir fichero");
        return 0;
    }
    return f_out;
}

void procesar_fichero(FILE *f_in, FILE *f_out, unsigned char clave){
    unsigned char buffer[1024] = {0}; // 1Kb
    size_t bytesleidos;
    while((bytesleidos = fread(&buffer, sizeof(unsigned char), 1024, f_in)) > 0){

        for(int j = 0; j < bytesleidos; j++){
            buffer[j] = buffer[j] ^ clave;
        }

        fwrite(&buffer, sizeof(unsigned char), bytesleidos, f_out);
    }
}