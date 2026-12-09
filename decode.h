#ifndef DECODE_H
#define DECODE_H

#include <stdio.h>
#include "types.h" // Contains user-defined types (Status, uint, OperationType)

/* 
 * Structure to store information required for
 * decoding secret file from Stego Image
 */
typedef struct _DecodeInfo
{
    /* Stego Image Info */
    char *stego_image_fname;
    FILE *fptr_stego_image;

    /* Secret File Info */
    char secret_fname[100];
    FILE *fptr_secret;
    char extn_secret_file[5];
    int extn_size;
    long size_secret_file;

    /* Decoded Data Buffer */
    char magic_string[3];

} DecodeInfo;

/* Decoding function prototypes */

/* Read and validate Decode args from argv */
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo);

/* Perform the decoding routine */
Status do_decoding(DecodeInfo *decInfo);

/* Get File pointer for input stego file */
Status open_decode_files(DecodeInfo *decInfo);

/* Skip 54 bytes BMP header */
Status skip_bmp_header(FILE *fptr_stego_image);

/* Decode Magic String */
Status decode_magic_string(DecodeInfo *decInfo);

/* Decode secret file extension size */
Status decode_secret_file_extn_size(DecodeInfo *decInfo);

/* Decode secret file extension */
Status decode_secret_file_extn(DecodeInfo *decInfo);

/* Decode secret file size */
Status decode_secret_file_size(DecodeInfo *decInfo);

/* Decode secret file data */
Status decode_secret_file_data(DecodeInfo *decInfo);

/* Extract a byte from 8 LSBs of stego buffer */
Status decode_lsb_to_byte(char *image_buffer, char *data);

/* Extract an integer/size from 32 LSBs of stego buffer */
Status decode_lsb_to_size(char *image_buffer, int *size);

#endif