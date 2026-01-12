/*
Name: Amulya M
Discription: Steganography project
Date: 29/07/2025
*/
#ifndef DECODE_H
#define DECODE_H
#include <stdio.h>
#include "types.h" // Contains user defined types

/* 
 * Structure to store information required for
 * encoding secret file to source Image
 * Info about output and intermediate data is
 * also stored
 */

#define MAX_SECRET_BUF_SIZE 1
#define MAX_IMAGE_BUF_SIZE (MAX_SECRET_BUF_SIZE * 8)
#define MAX_FILE_SUFFIX 4

typedef struct _DecodeInfo
{
    /* Stego Image Info */
    char *stego_image_fname;/*input file name*/
    FILE *fptr_stego_image;/*that file addr*/
    
    int extn_size;/*size of the hidden extension*/
    long file_size;/*size of the hidden data*/

    char file_extn_data[100];/*data of secret file*/
    
    /* outfile File Info */
    char output_fname[100];/*store output file name: secret.txt*/
    FILE *fptr_output_file;/*store output file addr*/

} DecodeInfo;


/* Decoding function prototype */

/* Check operation type */
OperationType check_operation_type(char **argv);/*char *argv   = *argv[1]//write in main file*/

/* Read and validate Encode args from argv */
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decinfo);/*struct ptr*/ 

/* Perform the encoding */
Status do_decoding(DecodeInfo *decinfo);

/* Get File pointers for i/p and o/p files */
Status open_stego_files(DecodeInfo *decinfo);

/* Get File pointers for i/p and o/p files */
Status open_decode_files(DecodeInfo *decinfo);

/* Store Magic String */
Status decode_magic_string(FILE *fptr_stego_image);

/*Decode size of secret file */
Status decode_secret_exten_size(DecodeInfo *decinfo);

/* Encode secret file extenstion */
Status decode_secret_file_extn(DecodeInfo *decinfo);

/* Encode secret file size */
Status decode_secret_file_size(DecodeInfo *decinfo);

/* Encode secret file data*/
Status decode_secret_file_data(DecodeInfo *decinfo);

/* Encode a byte into LSB of image data array */
char decode_byte_to_lsb(FILE *fptr);

/*encode the size of 32 */
Status decode_size_to_lsb(char *size);

#endif 