#include <stdio.h>
#include <string.h>
#include "decode.h"
#include "common.h"
#include "encode.h"
#include "types.h"
/*main
The manager of the app. 
It checks if you passed enough arguments, decides whether you want to hide data (-e) or extract data (-d), and calls the right helper functions to do the work. 
If anything goes wrong, it stops and prints an error.check_operation_typeThe gatekeeper. 
It looks at your flag argument (like argv[1]). 
If it matches "-e", it tells the program to encode. If it matches "-d", it tells it to decode. 
If it is anything else, it flags it as unsupported.
read_and_validate_encode_args
The sanity check for encoding. 
It makes sure your source image is a valid .bmp file, verifies your secret file exists, and sets up a default output file name if you didn't provide one.
do_encodingThe encoder. 
It opens your files, copies the original image headers over so the photo doesn't look broken, injects your secret data into the image's pixel bits, and saves the new "stego" image.
read_and_validate_decode_args
The sanity check for decoding. 
It ensures the stego image exists and figures out what name to give the secret file you are about to extract.
do_decodingThe extractor. 
It opens the stego image, reads the hidden bits to find out the secret file's size and extension, pulls the hidden data out of the pixels, and recreates your original secret file.*/
OperationType check_operation_type(char *);

int main(int argc, char *argv[]) // .aout -e <source_file> <secret_data_file> <optional>
{
    if(argc<3){
        printf("Insufficient Arguments.\n");
        return e_failure;
    }
    OperationType type =check_operation_type(argv[1]);
    if(type==e_encode){
        if(argc<4){
            printf("Invalid Arguments\n");
            return e_failure;
        }
        EncodeInfo encInfo;
        if (read_and_validate_encode_args(argv, &encInfo) == e_success){
            printf("Read and validate arguments passed.\n");
            if (do_encoding(&encInfo) == e_success){
                printf("Encoding finished.\n");
                return e_success;
            }
            else{
                printf("Encoding process failed.\n");
                return e_failure;
            }
        }
        else{
            printf("Invalid arguments. Format: ./a.out -e <source_file.bmp> <secret_file> [stego_file.bmp]\n");
            return e_failure;
        }
    }
    else if (type == e_decode){
        DecodeInfo decInfo;
        if (read_and_validate_decode_args(argv, &decInfo) == e_success){
            printf("Read and validate decode arguments passed.\n");
            if (do_decoding(&decInfo) == e_success){
                printf("Decoding finished.\n");
                return e_success;
            }
            else{
                printf("Decoding process failed.\n");
                return e_failure;
            }
        }
        else{
            printf("Invalid arguments. Format: ./a.out -d <stego_file.bmp> [output_file_name]\n");
            return e_failure;
        }
    }
    else{
        printf("Unsupported operation option.\n");
        return e_failure;
    }
    return e_success;
    //step 1 -> check check_operation_type(argv[1]) is returning e_encode or not
        // yes -> EncodeInfo encInfo;
            // check read_and_validate_encode_args(argv, &encInfo) is returning e_success or e_failure
                // failure -> print error msg and stop
                // success -> print success msg 
                            // check do_encoding(&encInfo) is returning e_success or e_failure
                                    // failure -> print error msg and stop
                                    // success -> print success msg and stop
}
OperationType check_operation_type(char *symbol)
{
    if(symbol!=NULL && strcmp(symbol,"-e")==0){
        return e_encode;
    }
    else if(symbol!=NULL && strcmp(symbol,"-d")==0){
        return e_decode;
    }
    else{
        return e_unsupported;
    }
    //step 1 -> check symbol is -e or not
        // yes -> return e_encode
    
    // step 2 -> check symbol is -d or not
        // yes -> return e_decode

    // return e_unsupported
}
