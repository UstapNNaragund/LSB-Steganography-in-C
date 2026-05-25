#include<stdio.h>
#include"encode.h"
#include"decode.h"
#include"types.h"
#include<string.h>


int main(int argc, char *argv[])
{
    if(check_operation_type(argv) == e_encode)
    {
        printf("Selected Encoding\n");
        EncodeInfo encoding;
        if(read_and_validate_encode_args(argv, &encoding) == e_success)
        {
            printf("Read and validate encode arg is a success\n");
            printf("-------started encoding-------\n");
            if(do_encoding(&encoding) == e_success)
            {
                printf("Encoding is successfully done\n");
            }
            else
            {
                printf("Failed to encode the data\n");\

                return 1;
            }
                
        }
        else
        {
            printf("Read and validate encode arg is a failuer\n");
            return 1;
        }
    }
    else if(check_operation_type(argv) == e_decode)
    {
        printf("Selected Decoding\n");
        DecodeInfo decode;
        if(read_and_validate_decode_args(argv, &decode) == e_success)
        {
            printf("Read and validate decode is successful\n");
            printf("-------Started decoding-------\n");
        if( do_decoding(&decode) == e_success)
        {
            printf("Decoding is Successfully done\n");
        }
        else
        {
            printf("Failed to decode the data\n");
        }
    }
    else
    {
        printf("Invalid arguments\nFor encoding : ./a.out -e beautiful.bmp secret.txt [stego.bmp]\nFor decoding : ./a.out -d stego.bmp [output.txt]");
    }
    return 0;
    }
}

    OperationType check_operation_type(char *argv[])
    {
        if (strstr(argv[1],"-e")!=NULL)
        {
            return e_encode;
        }
        else if(strstr(argv[1],"-d")!=NULL)
        {
            return e_decode;
        }
        else
        {
            return e_unsupported;
        }
        
    }


    
