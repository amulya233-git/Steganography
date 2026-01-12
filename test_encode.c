/*
Name: Amulya M
Discription: Steganography project
Date: 29/07/2025
*/
#include <stdio.h>
#include <string.h>
#include "encode.h"
#include "decode.h"
#include "types.h"

OperationType check_operation_type(char **argv)//dought
{
    //check if argv is -e or -d, if it is -e return e_encode, if it is -d return e_decode
    //if both are not return e_unsupport
    if(strcmp(argv[1], "-e") == 0)
    {
        return e_encode;
    }
    else if(strcmp(argv[1], "-d") == 0)
    {
        return e_decode;
    }
    else
    {
        printf("ERROR: Invalid command\n");
        return e_unsupported;
    }

}

int main(int argc, char *argv[])//passing CLA
{
    if(argc < 3)//checking condition for both encoding and decoding count in CL
    {
        printf("ERROR: Insufficient arguments provided\nINFO: Encoding -> ./a.out -e beautiful.bmp secret.txt [optonal file]\nINFO: Decoding -> ./a.out -d stego.bmp [optonal file]\n");
        return 0;
    }
    //fun to check encode or decode
    OperationType ret = check_operation_type(argv);//addr of that perticular str
    
    if(ret == e_encode)//for encoding
    {
        if(argc < 4)//checking for encoding CLA
        {
            printf("ERROR: Insufficient arguments provided for encode\n");
            return 0;
        }
        EncodeInfo encInfo;//variable for encoding
        printf("Do Encoding\n");
        
        if(read_and_validate_encode_args(argv, &encInfo) == e_success)
        {
            if(do_encoding(&encInfo) == e_success)
            {
                printf("ENCODING IS DONE SUCCESSFULLY\n");
            }
        }
        else
        {
            printf("Encoding not Possible!\n");
        }
        return 0;
    }
    else if(ret == e_decode)//for decoding
    {
        if(argc < 3)//check for decode CL
        {
            printf("ERROR: Insufficient arguments provided for decode\n");
            return 0;
        }
        DecodeInfo decinfo;//variable for decoding
        printf("Do Decoding\n");
        if(read_and_validate_decode_args(argv, &decinfo) == d_success)
        {
            printf("Decoding\n");
            if(do_decoding(&decinfo) == d_success)
            {
                printf("DECODING IS DONE SUCCESSFULLY\n");
            }
        }      
       else
       {
           printf("Decoding not Possible!\n");
       }
      return 0;
    }
}
