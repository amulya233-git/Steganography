/*
Name: Amulya M
Discription: Steganography project
Date: 29/07/2025
*/
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "encode.h"
#include "types.h"
#include "common.h"

/* Function Definitions */

/* Get image size
 * Input: Image file ptr
 * Output: width * height * bytes per pixel (3 in our case)
 * Description: In BMP Image, width is stored in offset 18,
 * and height after that. size is 4 bytes
 */
uint get_image_size_for_bmp(FILE *fptr_image)
{
    uint width, height;
    // Seek to 18th byte
    fseek(fptr_image, 18, SEEK_SET);

    // Read the width (an int)
    fread(&width, sizeof(int), 1, fptr_image);
    printf("width = %u\n", width);
+
    // Read the height (an int)
    fread(&height, sizeof(int), 1, fptr_image);
    printf("height = %u\n", height);

    // Return image capacity
    return width * height * 3;
}

/* 
 * Get File pointers for i/p and o/p files
 * Inputs: Src Image file, Secret file and
 * Stego Image file
 * Output: FILE pointer for above files
 * Return Value: e_success or e_failure, on file errors
 */
Status open_files(EncodeInfo *encInfo)
{
    // Src Image file
    encInfo->fptr_src_image = fopen(encInfo->src_image_fname, "r");
    // Do Error handling
    if (encInfo->fptr_src_image == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->src_image_fname);

    	return e_failure;
    }

    // Secret file
    encInfo->fptr_secret = fopen(encInfo->secret_fname, "r");
    // Do Error handling
    if (encInfo->fptr_secret == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->secret_fname);

    	return e_failure;
    }

    // Stego Image file
    encInfo->fptr_stego_image = fopen(encInfo->stego_image_fname, "w");
    // Do Error handling
    if (encInfo->fptr_stego_image == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->stego_image_fname);

    	return e_failure;
    }

    // No failure return e_success
    return e_success;
}

Status read_and_validate_encode_args(char *argv[], EncodeInfo *encInfo)
{
    //validate and store source image
    if(strstr(argv[2], ".bmp") != NULL)
    {
        encInfo->src_image_fname = argv[2];//storing src file name
        printf("%s\n",encInfo->src_image_fname);
    }
    else
    {
        printf("ERROR: source image file must be in .bmp flie\n");
        return e_failure;
    }

    // Validate and store secret file (any extension allowed)
    FILE *test_fp = fopen(argv[3], "rb");
    if (test_fp == NULL)
    {
       perror("fopen");
       fprintf(stderr, "ERROR: Cannot open secret file: %s\n", argv[3]);
       return e_failure;
    }
    fclose(test_fp);
     //store the file namr
     encInfo->secret_fname = argv[3];
     printf("%s\n",encInfo->secret_fname);

    /*validate and store secret file name only for txt, if(strstr(argv[3], ".txt") != NULL);encInfo->secret_fname=argv[3];*/
        
        //extract extension from secret file name
        char *c = strrchr(argv[3], '.');
        if(c != NULL)
        {
          strcpy(encInfo->extn_secret_file, c);//storeing
        }
        else
        {
            printf("ERROR: No extion is found in secret file");
            return e_failure;
        }
    
    //for optional file
    if(argv[4] != NULL)//checking optional file
    {
        if(strstr(argv[4], ".bmp") != NULL)
        {
            encInfo->stego_image_fname=argv[4];
            printf("%s\n",encInfo->stego_image_fname);
        }
        else
        {
            printf("ERROR: output image must be a '.bmp' file\n");
            return e_failure;
        }
    }
    else//creating default file
    {
        printf("Info: Output file is not provided. Using default file: stego.bmp\n");
        encInfo->stego_image_fname = "stego.bmp";
        printf("%s\n",encInfo->stego_image_fname);
    }
    return e_success;
}

uint get_file_size(FILE *fptr)
{
    //s1: move the pos to the EOF with fseek
    if(fseek(fptr, 0, SEEK_END) != 0)
    return -1;
    //s2: return the pos with ftell
    return ftell(fptr);//setting position
}

Status check_capacity(EncodeInfo *encInfo)
{
    //get the total image capacity in byte(except 54-byte bmp)
    uint image_capacity = get_image_size_for_bmp(encInfo->fptr_src_image);//src image size
    //get the size of the secret file in byte
    encInfo->size_secret_file = get_file_size(encInfo->fptr_secret);//collecting in struct member and call fun to file size, secret file size
    
    //checking image has enough capacity
    if(image_capacity >= 54 + // BMP header size (not used for encoding)
        (strlen(MAGIC_STRING)*8) + // Space to store magic string (each char = 8 bits)
        32 + // Space to store the size of the file extension (int = 32 bits, 3, 4)
        (strlen(encInfo->extn_secret_file)*8) +  // Space to store file extension
        32 + // Space to store size of the actual secret file (int = 32 bits)
        (encInfo->size_secret_file * 8))  // Space to store the entire content of the secret file
    {
        return e_success;
    }
    else
    {
        printf("ERROR: Image doesn't have enough capacity to hide the secret file.\n");
        return e_failure;
    }
}

Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_stego_image)
{
    rewind(fptr_src_image);//move file pointer to beginning
    char buffer[54];//additional array to store
    //read 54 byte from src and store into buffer
    if(fread(buffer, 54, 1, fptr_src_image) != 1)
    {
        printf("ERROR: Failed to read bmp header from source file\n");
        return e_failure;
    }
    //write 54 byte to dest  
    if(fwrite(buffer, 54, 1, fptr_stego_image) != 1)
    {
        printf("ERROR: Failed to write bmp header to destination file\n");
        return e_failure;
    }

    return e_success;
}

/*Function to encode a magic string into the image. This helps in identifying if the image contains hidden data*/
Status encode_magic_string(EncodeInfo *encInfo, char *magic_string)
{
    // Call the function that encode data into the image using LSB method
    // - magic_string: the string to hide ("#*")
    // - strlen(magic_string): how many characters to hide
    if(encode_data_to_image(magic_string, strlen(magic_string), encInfo->fptr_src_image, encInfo->fptr_stego_image) == e_failure)
    {
        fprintf(stderr, "ERROR: Failed to encode magic string into image.\n");
        return e_failure;
    }
    return e_success;
}

Status encode_data_to_image(char *data, int size, FILE *fptr_src_image, FILE *fptr_stego_image)//generic file
{
    char image_buffer[8];//buffer to hold 8 byte of image data
    for(int i=0; i<size; i++)//loop for each byte
    {
    //s1: read 8 byes from , src_image, 
      if(fread(image_buffer, 8, 1, fptr_src_image) != 1)
      {
        printf("ERROR: Failed to read image data for encoding byte\n");
        return e_failure;
      }
    //s2: call encode_byte_to_lsb to encode 1 byte from secret data
    encode_byte_to_lsb(data[i], image_buffer);
    //s3: write 8 byte to stego_image
       if(fwrite(image_buffer, 8, 1, fptr_stego_image) != 1)
       {
         printf("ERROR: Failed to write encoded byte to stego image\n");
         return e_failure;
       }
    }
    return e_success;
}

Status encode_byte_to_lsb(char data, char *image_buffer)
{
    //get a msb bit in data, clear a lsb bit in image_buffer, then do | operation
    for(int i=0; i<8; i++)
    {
        //Extract the (7 - i)th bit from data
        int bit = ((data & (1 << (7-i))) >> (7-i));
        image_buffer[i] = (image_buffer[i] & ~1) | bit;
    }
    return e_success;
}


Status encode_size_to_lsb(int data, char *image_buffer)
{
    for(int i=0; i<32; i++)//loop to encode all 32 bits
    {
        // Step 1: Extract the (31 - i)th bit from 'data'
        int bit = ((data & (1 << (31-i))) >> (31-i));
        // Step 2: Clear the LSB of the corresponding image byte and set it to the extracted bit
        image_buffer[i] = (unsigned int)(image_buffer[i] & ~1) | bit;
    }
    return e_success;
}

Status encode_secret_extn_size(long exten_size, EncodeInfo *encInfo)
{
    char image_buffer[32];

    //read bytes from src file
    if (fread(image_buffer, 32, 1, encInfo->fptr_src_image) != 1)
    {
        printf("ERROR: Failed to read from source image for extn size encoding.\n");
        return e_failure;
    }

    //call encode_size_to_lsb to encode size of extention
    encode_size_to_lsb(exten_size, image_buffer);

    //write modified bytes to stego image
    if (fwrite(image_buffer, 32, 1, encInfo->fptr_stego_image) != 1)
    {
        printf("ERROR: Failed to write extn size to stego image.\n");
        return e_failure;
    }

    return e_success;
}

Status encode_secret_file_extn(char *extn, EncodeInfo *encInfo)
{
    //call fun to encode extension string into image
    if(encode_data_to_image(extn, strlen(extn), encInfo->fptr_src_image, encInfo->fptr_stego_image) == e_failure)
    {
        printf("ERROR: Failed to encode secret file extension\n");
        return e_failure;
    }
    return e_success;
}

Status encode_secret_file_size(long file_size, EncodeInfo *encInfo)
{
    char image_buffer[32];
    //read 32 bytes from src
    if(fread(image_buffer, 32, 1, encInfo->fptr_src_image) != 1)
    {
        printf("ERROR: Failed to read from source image for file size encoding\n");
        return e_failure;
    }
    //call the size_to_lsb()
    encode_size_to_lsb(file_size, image_buffer);
    //write 32 bytes to the stego
    if(fwrite(image_buffer, 32, 1, encInfo->fptr_stego_image) != 1)
    {
        printf("ERROR: Failed to write encoded file size to stego image\n");
        return e_failure;
    }
    return e_success;
}
/*the other way to do this function
Status encode_secret_file_size(long file_size, EncodeInfo *encInfo)
{
   return encode_secret_exten_size(strlen(encInfo->extn_secret_file), encInfo);
}*/

Status encode_secret_file_data(EncodeInfo *encInfo)
{
    // Allocate a buffer to hold the entire secret file's data
    char *data = malloc(encInfo->size_secret_file);
    if (data == NULL)
    {
       fprintf(stderr, "ERROR: Memory allocation failed for secret data.\n");
       return e_failure;
    }

    rewind(encInfo->fptr_secret);//move to beginning of the secret file 

    //read the secret data and store into a local array[data]
    // fread returns number of bytes actually read, we check it against expected size
    if (fread(data, 1, encInfo->size_secret_file, encInfo->fptr_secret) != encInfo->size_secret_file)
    {
        fprintf(stderr, "ERROR: Failed to read secret file data.\n");
        return e_failure;
    }
    // Encode the secret file data into the image using LSB steganography
    if (encode_data_to_image(data, encInfo->size_secret_file, encInfo->fptr_src_image, encInfo->fptr_stego_image) == e_failure)
    {
        fprintf(stderr, "ERROR: Failed to encode secret data into image.\n");
        return e_failure;
    }
    free(data);// Free the allocated memory after encoding is done
    return e_success;
}

// Function to copy all remaining data from source image to destination image
Status copy_remaining_img_data(FILE *src, FILE *dest)
{
    char ch;
// Read one byte at a time from source image until (EOF)
    while(fread(&ch, 1, 1, src) > 0)
    {
        // Write that byte to the destination (stego image)
        if(fwrite(&ch, 1, 1, dest) != 1)
        {
            printf("ERROR: Failed to write remaining image data\n");
            return e_failure;
        }
    }
    return e_success;
}

Status do_encoding(EncodeInfo *encInfo)
{
   if(open_files(encInfo) == e_failure)//bcz we pass variable name not addr of variable , 
   {
     //error msz and return e_failure
     printf("ERROR: Failed to open required files\n");
     return e_failure;
   }
   else{
    printf("INFO: Opening files are complected\n");
   }
   //capacity fun
   if(check_capacity(encInfo) == e_failure)
   {
    printf("ERROR: Insufficient image capacity\n");
    return e_failure;
   }
   else{
    printf("INFO: Capacity checking is complected\n");
   }
   //bmp header fun
   if(copy_bmp_header(encInfo->fptr_src_image, encInfo->fptr_stego_image) == e_failure)
   {
    printf("ERROR: Failed to Copy bmp heade is failed\n");
    return e_failure;
   }
   else{
    printf("INFO: Copying bmp header to destination image is complected\n");
   }
//magic string fun
   if(encode_magic_string(encInfo, MAGIC_STRING) == e_failure)
   {
    printf("ERROR: Failed to encode Magic string into image\n");
    return e_failure;
   }
   else{
    printf("INFO: Encoding of magic string is complected\n");
   }
   //extn size fun
   if(encode_secret_extn_size(strlen(encInfo->extn_secret_file), encInfo) == e_failure)
   {
    printf("ERROR: Failed to encode secret file extension size\n");
    return e_failure;
   }
   else{
    printf("INFO: Encoding the size of extension is complected\n");
   }
//secret file extn fun
   if(encode_secret_file_extn(encInfo->extn_secret_file, encInfo) == e_failure)
   {
    printf("ERROR: Failed to encode secret file extension\n");
    return e_failure;
   }
   else{
    printf("INFO: Encoding of secret file extension is complected\n");
   }
//secret file size fun
   if(encode_secret_file_size(encInfo->size_secret_file, encInfo) == e_failure)
   {
     printf("ERROR: Failed to encode secret file size\n");
    return e_failure;
   }
   else{
    printf("INFO: Encoding the size of the secret file is complected\n");
   }
//data of secret file fun
   if(encode_secret_file_data(encInfo) == e_failure)
   {
      printf("ERROR: Failed to encode secret file data\n");
    return e_failure;
   }
   else{
    printf("INFO: Encoding the data of secret file is complected\n");
   }
//remaining data fun
   if(copy_remaining_img_data(encInfo->fptr_src_image, encInfo->fptr_stego_image) == e_failure)
   {
      printf("ERROR: Failed to copy remaining image data\n");
    return e_failure;
   }
   else{
    printf("INFO: Encoding the remaining data from source file is complected\n");
   }
  
   return e_success;  
}
