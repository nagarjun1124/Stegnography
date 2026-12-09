#include<stdio.h>
#include<string.h>
#include "encode.h"
#include "common.h"
#include "decode.h"
#include "types.h"
Status read_and_validate_decode_args(char *argv[],DecodeInfo *decInfo){
    if (argv[2] != NULL && strstr(argv[2], ".bmp") != NULL){
        decInfo->stego_image_fname = argv[2];
    }
    else{
        return e_failure;
    }
    if (argv[3] != NULL){
        strcpy(decInfo->secret_fname, argv[3]);
    }
    else{
        strcpy(decInfo->secret_fname, "output");
    }
    return e_success;
}
Status open_decode_files(DecodeInfo *decInfo){
    decInfo->fptr_stego_image = fopen(decInfo->stego_image_fname, "r");
    if (decInfo->fptr_stego_image == NULL){
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", decInfo->stego_image_fname);
        return e_failure;
    }
    return e_success;
}
Status skip_bmp_header(FILE *fptr_stego_image){
    if(fseek(fptr_stego_image,54,SEEK_SET)==0){
        return e_success;
    }
    return e_failure;
}
Status decode_magic_string(DecodeInfo *decInfo)
{
    char buffer[8];
    int len = strlen(MAGIC_STRING);
    for (int i = 0; i < len; i++){
        fread(buffer, 1, 8, decInfo->fptr_stego_image);
        decode_lsb_to_byte(buffer, &decInfo->magic_string[i]);
    }
    decInfo->magic_string[len] = '\0';
    if (strcmp(decInfo->magic_string, MAGIC_STRING) == 0){
        return e_success;
    }
    return e_failure;
}
Status decode_secret_file_extn_size(DecodeInfo *decInfo)
{
    char buffer[32];
    fread(buffer, 1, 32, decInfo->fptr_stego_image);
    decode_lsb_to_size(buffer, &decInfo->extn_size);
    return e_success;
}
Status decode_secret_file_extn(DecodeInfo *decInfo)
{
    char buffer[8];
    for (int i = 0; i < decInfo->extn_size; i++)
    {
        fread(buffer, 1, 8, decInfo->fptr_stego_image);
        decode_lsb_to_byte(buffer, &decInfo->extn_secret_file[i]);
    }
    decInfo->extn_secret_file[decInfo->extn_size] = '\0';
    strcat(decInfo->secret_fname, decInfo->extn_secret_file);
    return e_success;
}
Status decode_secret_file_size(DecodeInfo *decInfo)
{
    char buffer[32];
    fread(buffer, 1, 32, decInfo->fptr_stego_image);
    decode_lsb_to_size(buffer, (int *)&decInfo->size_secret_file);
    return e_success;
}
Status decode_secret_file_data(DecodeInfo *decInfo)
{
    decInfo->fptr_secret = fopen(decInfo->secret_fname, "w");
    if (decInfo->fptr_secret == NULL){
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s for writing\n", decInfo->secret_fname);
        return e_failure;
    }
    char buffer[8];
    char ch;
    for (int i = 0; i < decInfo->size_secret_file; i++){
        fread(buffer, 1, 8, decInfo->fptr_stego_image);
        decode_lsb_to_byte(buffer, &ch);
        fwrite(&ch, 1, 1, decInfo->fptr_secret);
    }
    fclose(decInfo->fptr_secret);
    return e_success;
}
Status decode_lsb_to_byte(char *image_buffer, char *data)
{
    char val = 0;
    for (int i = 0; i < 8; i++)
    {
        val = val | ((image_buffer[i] & 1) << (7 - i));
    }
    *data = val;
    return e_success;
}
Status decode_lsb_to_size(char *image_buffer, int *size)
{
    int val = 0;
    for (int i = 0; i < 32; i++)
    {
        val = val | ((image_buffer[i] & 1) << (31 - i));
    }
    *size = val;
    return e_success;
}
Status do_decoding(DecodeInfo *decInfo)
{
    printf("Opening files for decoding...\n");
    if (open_decode_files(decInfo) != e_success)
        return e_failure;
    printf("Skipping BMP header...\n");
    if (skip_bmp_header(decInfo->fptr_stego_image) != e_success) 
        return e_failure;
    printf("Decoding magic string...\n");
    if (decode_magic_string(decInfo) != e_success){
        printf("ERROR: Magic string match failed. Not a valid stego image!\n");
        return e_failure;
    }
    printf("SUCCESS: Magic string verified.\n");
    printf("Decoding extension size...\n");
    if (decode_secret_file_extn_size(decInfo) != e_success) 
        return e_failure;
    printf("Decoding extension...\n");
    if (decode_secret_file_extn(decInfo) != e_success) 
        return e_failure;
    printf("Decoding secret file size...\n");
    if (decode_secret_file_size(decInfo) != e_success) 
        return e_failure;
    printf("Decoding secret data into file %s...\n", decInfo->secret_fname);
    if (decode_secret_file_data(decInfo) != e_success) 
        return e_failure;
    fclose(decInfo->fptr_stego_image);
    return e_success;
}