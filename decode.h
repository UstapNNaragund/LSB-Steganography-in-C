#ifndef DECODE_H
#define DECODE_H

#include "types.h"
#include <stdio.h>

typedef struct _DecodeInfo
{
char *stego_fname; //Stego file name to open
FILE *fptr_stego_image; // stego image file pointer to read
char image_data[8]; //temp buffer to hold 8 pixels
char *output_fname; //output filename to create the decode data
FILE *fptr_output;  //output file pointer to write the output message
char extn_secret_file[8]; //output file extention pointer
long secreat_file_size;  //to decode character size  from stego
}DecodeInfo;


// 1. to validate argv[2] is .bmp and argv[3] is output file
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo);

// 2. To decode the stego image
Status do_decoding(DecodeInfo *decInfo);

// 3. To open the decode info - file name, stego image....
Status open_decode_files(DecodeInfo *decInfo);

// 4. Decode the magic string #*
Status decode_magic_string(DecodeInfo *decInfo);

// 5. Takes image_buffer, return 1 decoder char
char decode_byte_from_lsb(char *image_buffer);

// 6. Decode the size of secreat file
int decode_size(char *image_buffer);

//7. TO decode the secreat file data
Status decode_secret_file_data(DecodeInfo *decInfo);

#endif