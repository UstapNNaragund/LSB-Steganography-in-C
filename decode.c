#include <stdio.h>
#include "encode.h"
#include "decode.h"
#include "types.h"
#include <string.h>
#include "common.h"

Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo)
{
    if(strstr(argv[2],".bmp") != NULL)
    {
        decInfo -> stego_fname = argv[2];
    }
    else{
        return e_failure;
    }
    if(argv[3] != NULL && strstr(argv[3],".txt") != NULL)
    {
        decInfo -> output_fname = argv[3];
    }
    else
    {
        decInfo -> output_fname = "output.txt";
    }
    return e_success;
}

Status open_decode_files(DecodeInfo *DecInfo)
{

    DecInfo -> fptr_stego_image = fopen(DecInfo -> stego_fname, "rb");
    if(DecInfo -> fptr_stego_image == NULL)
    {
        perror("fopen");
        fprintf(stderr, "Error :Unable to open file %s\n", DecInfo -> stego_fname);
        return e_failure;
    }
    DecInfo -> fptr_output = fopen(DecInfo -> output_fname, "wb");
    if(DecInfo -> fptr_output == NULL)
    {
        perror("fopen");
        fprintf(stderr, "Error: Unable to open file %s\n",DecInfo -> output_fname);
        return e_failure;
    }
    return e_success;

}
char decode_byte_from_lsb(char *image_buffer)
{
    char data = 0;
    for(int i = 0; i < 8; i++)
    {
        data = (data << 1) | (image_buffer[i] & 1);
    }

    return data;
}

Status decode_magic_string(DecodeInfo *DecInfo)
{
 char str[3];
 fseek(DecInfo -> fptr_stego_image, 54, SEEK_SET);

 for(int i = 0; i < 2; i++)
 {
    fread(DecInfo -> image_data, 8, 1, DecInfo -> fptr_stego_image);
    str[i] = decode_byte_from_lsb(DecInfo -> image_data);
 }

 str[2] ='\0';

 if(strcmp(str, MAGIC_STRING) == 0)
 {
    return e_success;
 }
 else
 {
   return e_failure;
 }
}

int decode_size(char *image_buffer)
{
    int size = 0;
    for(int i = 0; i < 32; i++)
    {
        size = (size << 1) | (image_buffer[i] & 1);
    }
    return size;

}


Status do_decoding(DecodeInfo *DecInfo)
{
    if(open_decode_files(DecInfo) == e_success)
    {
      printf("opened the files successfully\n");
      if(decode_magic_string(DecInfo) == e_success)
      {
        printf("Decode magic string is successful\n");

        char buffer[32];
        fread(buffer, 32, 1, DecInfo -> fptr_stego_image);

        int extn_size =decode_size(buffer);
        printf("Extension size =%d\n",extn_size);
        // ← step 3: decode extension (MISSING!)
        for(int i = 0; i < extn_size; i++)
        {
        fread(DecInfo->image_data, 8, 1, DecInfo->fptr_stego_image);
        DecInfo->extn_secret_file[i] = decode_byte_from_lsb(DecInfo->image_data);
        }
        DecInfo->extn_secret_file[extn_size] = '\0';
        printf("Extension = %s\n", DecInfo->extn_secret_file);

        char buffer2[32];
        fread(buffer2, 32, 1, DecInfo->fptr_stego_image);
        DecInfo->secreat_file_size = decode_size(buffer2);
        printf("Secret file size = %ld\n", DecInfo->secreat_file_size);


        for(int i =0; i <DecInfo -> secreat_file_size; i++)
        {
            fread(DecInfo -> image_data, 8, 1, DecInfo -> fptr_stego_image);
            char ch = decode_byte_from_lsb(DecInfo -> image_data);
            fwrite(&ch, 1, 1, DecInfo -> fptr_output );
        }
        printf("Decode secret file data successfully\n");
        return e_success;
      }

      else
      {
        printf("Failed to decode magic string\n");
        return e_failure;
      }
    }
    else
    {
        printf("Failed to open files\n");
        return e_failure;
    }
 
}
    