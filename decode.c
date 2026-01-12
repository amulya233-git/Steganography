/*
Name: Amulya M
Discription: Steganography project
Date: 29/07/2025
*/
#include <stdio.h>
#include <string.h>
#include "decode.h"
#include "types.h"
#include "common.h"

Status read_and_validate_decode_args(char *argv[], DecodeInfo *decinfo)
{
    //validate and store source image
    if(strstr(argv[2], ".bmp") != NULL)
    {
        decinfo->stego_image_fname = argv[2];//storing file name
        printf("%s\n",decinfo->stego_image_fname);//printing for verification
    }
    else
    {
        printf("ERROR: source image file must be in .bmp flie\n");
        return d_failure;
    }

    //for optional file
    if(argv[3] != NULL)//checking optional file
    {
            strcpy(decinfo->output_fname, argv[3]);//->we use pointer to store into array
            printf("%s\n",decinfo->output_fname);
    }
    else//creating default file
    {
        printf("Info: Output file is not provided. Using default file: Decoded\n");
        strcpy(decinfo->output_fname, "Decoded");
        printf("%s\n",decinfo->output_fname);
    }
    return d_success;
}

Status do_decoding(DecodeInfo *decinfo)
{
   if(open_stego_files(decinfo) == d_failure)//bcz we pass variable name not addr of variable , 
   {
     //error msz and return e_failure
     printf("ERROR: Failed to open required files\n");
     return d_failure;
   }
   else{
    printf("INFO: Opening decode file is complected\n");
   }

   if(decode_magic_string(decinfo->fptr_stego_image) == d_failure)
   {
    printf("ERROR: Failed to decode Magic string \n");
    return e_failure;
   }
   else{
     printf("INFO: Decoding magic string is complected\n");
   }

   if(decode_secret_exten_size(decinfo) == d_failure)
   {
    printf("ERROR: Failed to decode secret file extension size\n");
    return d_failure;
   }
   else{
     printf("INFO: Decoding of secret file extension size is complected\n");
   }

   if(decode_secret_file_extn(decinfo) == d_failure)
   {
    printf("ERROR: Failed to decode secret file extension data\n");
    return d_failure;
   }
   else{
     printf("INFO: Decoding of secret file extension is complected\n");
   }

   if(open_decode_files(decinfo) == d_failure)//bcz we pass variable name not addr of variable , 
   {
     //error msz and return e_failure
     printf("ERROR: Failed to open required files\n");
     return d_failure;
   }
   else{
    printf("INFO: Opening decode file is complected\n");
   }

   if(decode_secret_file_size(decinfo) == d_failure)
   {
      printf("ERROR: Failed to decode secret file size\n");
    return d_failure;
   }
   else{
     printf("INFO: Decoding the size of secret file is complected\n");
   }

   if(decode_secret_file_data(decinfo) == d_failure)
   {
      printf("ERROR: Failed to decode secret file data\n");
    return d_failure;
   }
   else{
     printf("INFO: Decoding the data of secret file is complected\n");
   }

   return d_success;
}

Status open_stego_files(DecodeInfo *decinfo)
{
    //open stego Image file in read mode
    decinfo->fptr_stego_image = fopen(decinfo->stego_image_fname, "rb");
    // Do Error handling
    if (decinfo->fptr_stego_image == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", decinfo->stego_image_fname);
    	return d_failure;
    }
    return d_success;
}

Status decode_magic_string(FILE *fptr_stego_image)
{
    if (fptr_stego_image == NULL)//optional
    {
        fprintf(stderr, "ERROR: Stego image file pointer is NULL.\n");
        return d_failure;
    }  

    char magic_str[3];//declaring size bcz we know '#*' size 2+1 for '\0'
    fseek(fptr_stego_image, 54, SEEK_SET);//to set to 54th bcz upto 54 its headder we don't need that

    for(int i=0; i<2; i++)
    {
        magic_str[i] = decode_byte_to_lsb(fptr_stego_image);//calling byte to lsb
    }
    magic_str[2]='\0';//storing '\0'

    if(strcmp(magic_str, MAGIC_STRING) == 0)//comparing the decoded magic to original magic string
    {
        printf("Magic string are Same\n");
        printf("Decoded magic string: %s\n", magic_str);
        return d_success;
    }
    else
    {
        printf("Magic string are NOT Same\n");
        return d_failure;
    }
}

char decode_byte_to_lsb(FILE *fptr)
{
    char ch=0;
    char image_buffer[8];//additional array to store

    //read 8 bytes from image
    if(fread(image_buffer, 8, 1, fptr) != 1)
    {
       fprintf(stderr, "ERROR: Failed to read image buffer in decode_byte_to_lsb\n");
       return 0;
    }
    
    for (int i = 0; i < 8; i++)
    {
        ch = ((image_buffer[i] & 1) << (7 - i)) | ch;//logic part
    }
    return ch;//returning to where it called
}

Status decode_secret_exten_size(DecodeInfo *decinfo)
{
    char size[32];//additional array to store

    // Read 32 bytes (each containing 1 LSB)
    for (int i = 0; i < 32; i++) 
    {
        int byte = fgetc(decinfo->fptr_stego_image);
        if (byte == EOF)
        {
            fprintf(stderr, "ERROR: Unexpected EOF while reading extension size\n");
            return d_failure;
        }
        size[i] = byte;//storing one by one
    }

    // Decode the 32 LSBs into an integer
    decinfo->extn_size = decode_size_to_lsb(size);
    printf("Decode extension size: %d\n", decinfo->extn_size);

    return d_success;
}

Status decode_size_to_lsb(char *size)
{
   unsigned int ch=0;//initialization to 0 to avoid GV value
   
   for(int i=0; i<32; i++)//loop upto 32 bcz its a intiger value 
   {
     ch =((size[i] & 1 ) << (31-i)) | ch;
     //ch = (ch << 1) | (size[i] & 1); Collect LSBs into int two ways of logic
   }
   return ch;
}

Status decode_secret_file_extn(DecodeInfo *decinfo)
{
    //decode extension character
   for(int i=0; i<decinfo->extn_size; i++)
   {
       decinfo->file_extn_data[i] = decode_byte_to_lsb(decinfo->fptr_stego_image);
   }
   decinfo->file_extn_data[decinfo->extn_size] = '\0';//null terminate

   //debug print
   printf("Decoded file extension:%s\n", decinfo->file_extn_data);
  //Check for buffer overflow risk before strcat, overflow the array leading to undefined behavior, memory corruption, or a crash.
   if (strlen(decinfo->output_fname) + strlen(decinfo->file_extn_data) < sizeof(decinfo->output_fname))
    {
      strcat(decinfo->output_fname, decinfo->file_extn_data);//combinaning
      printf("Concatinated file: %s\n", decinfo->output_fname);
    }
     else
    {
        fprintf(stderr, "ERROR: Output file name + extension too long\n");
        return d_failure;
    }

    return d_success;
}

Status open_decode_files(DecodeInfo *decinfo)
{
    //open output file in write mode
    decinfo->fptr_output_file = fopen(decinfo->output_fname, "wb");
    if (decinfo->fptr_output_file == NULL)
    {
       perror("fopen");
       fprintf(stderr, "ERROR: Unable to open output file %s\n", decinfo->output_fname);
       return d_failure;
    }

    // No failure return e_success
    printf("INFO: Files opened successfully\n");
    return d_success;
}

Status decode_secret_file_size(DecodeInfo *decinfo)
{
   char size[32];//creating array to store
    if(fread(size, 32, 1, decinfo->fptr_stego_image) != 1)//checking to 1 means success, 0 or -1 is fail
    {
      fprintf(stderr, "Error: Failed to read 32 bytes for file size\n");
        return d_failure;  
    }
    decinfo->file_size = decode_size_to_lsb(size);
    printf("Decoded file size: %ld\n", decinfo->file_size);

    return d_success;
}

Status decode_secret_file_data(DecodeInfo *decinfo)
{
    char file_data;
    for(int i=0; i<decinfo->file_size; i++)
   {
       file_data = decode_byte_to_lsb(decinfo->fptr_stego_image);
       if(fwrite(&file_data, 1, 1, decinfo->fptr_output_file) != 1)
       {
          fprintf(stderr, "ERROR: Failed to write byte %d to output file\n", i);
          return d_failure;
       }
       //fputc(file_data, decinfo->fptr_output_file);
   }
   return d_success;
}