#include <stdio.h>
#include <string.h>
#include "decode.h"
#include "common.h"

/* Read and validate arguments */
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo)
{
    if (strrchr(argv[2], '.') != NULL && strcmp(strrchr(argv[2], '.'), ".bmp") == 0)
        decInfo->stego_image_fname = argv[2];
    else
        return e_failure;

    if (argv[3] != NULL)
        strcpy(decInfo->output_fname, argv[3]);
    else
        strcpy(decInfo->output_fname, "output");

    return e_success;
}

/* Open files */
Status open_decode_files(DecodeInfo *decInfo)
{
    /* Open in binary mode -- BMP data must not go through
       text-mode newline translation or bytes get corrupted */
    decInfo->fptr_stego_image = fopen(decInfo->stego_image_fname, "rb");

    if (decInfo->fptr_stego_image == NULL)
    {
        printf("Unable to open %s\n", decInfo->stego_image_fname);
        return e_failure;
    }

    return e_success;
}

/* Decode one character */
char decode_byte_from_lsb(char *image_buffer)
{
    char ch = 0;

    for (int i = 0; i < 8; i++)
    {
        ch = ch << 1;
        ch = ch | (image_buffer[i] & 1);
    }

    return ch;
}

/* Decode one integer */
int decode_int_from_lsb(char *image_buffer)
{
    int num = 0;

    for (int i = 0; i < 32; i++)
    {
        num = num << 1;
        num = num | (image_buffer[i] & 1);
    }

    return num;
}

/* Decode magic string */
Status decode_magic_string(DecodeInfo *decInfo)
{
    char ch;

    for (int i = 0; i < 2; i++)
    {
        if (fread(decInfo->image_data, 8, 1,  decInfo->fptr_stego_image) != 1)
            return e_failure;

        ch = decode_byte_from_lsb ( decInfo->image_data);

        decInfo->magic_string[i] = ch;
    }
    decInfo->magic_string[2] = '\0';

    if (strcmp(decInfo->magic_string, MAGIC_STRING) == 0)
    {
        printf("Magic string matched\n");
        return e_success;
    }

    return e_failure;
}

/* Decode extension size */
Status decode_extn_size(int *size, DecodeInfo *decInfo)
{
    if (fread(decInfo->image_data, 32, 1, decInfo->fptr_stego_image) != 1)
        return e_failure;

    *size = decode_int_from_lsb( decInfo->image_data);

    if (*size < 0 || *size >= MAX_DEC_FILE_SUFFIX)
    {
        printf("Invalid extension size decoded\n");
        return e_failure;
    }

    return e_success;
}

/* Decode extension */
Status decode_secret_file_extn(int size, DecodeInfo *decInfo)
{
    char ch;

    for (int i = 0; i < size; i++)
    {
        if (fread(decInfo->image_data, 8, 1, decInfo->fptr_stego_image) != 1)
            return e_failure;

        ch = decode_byte_from_lsb(decInfo->image_data);

        decInfo->extn_secret_file[i] = ch;
    }

    decInfo->extn_secret_file[size] = '\0';

    strncat(decInfo->output_fname,
            decInfo->extn_secret_file,
            sizeof(decInfo->output_fname) - strlen(decInfo->output_fname) - 1);

    return e_success;
}

/* Decode secret file size */
Status decode_secret_file_size(long *size,
                               DecodeInfo *decInfo)
{
    if (fread(decInfo->image_data,
              32,
              1,
              decInfo->fptr_stego_image) != 1)
        return e_failure;

    *size = decode_int_from_lsb(
                decInfo->image_data);

    if (*size < 0)
    {
        printf("Invalid secret file size decoded\n");
        return e_failure;
    }

    decInfo->size_secret_file = *size;

    return e_success;
}

/* Decode secret file data */
Status decode_secret_file_data(DecodeInfo *decInfo)
{
    /* Binary mode: secret file may not be plain text */
    decInfo->fptr_output = fopen(decInfo->output_fname, "wb");

    if (decInfo->fptr_output == NULL)
        return e_failure;

    char ch;

    for (long i = 0; i < decInfo->size_secret_file; i++)
    {
        if (fread(decInfo->image_data, 8, 1, decInfo->fptr_stego_image) != 1)
        {
            fclose(decInfo->fptr_output);
            return e_failure;
        }

        ch = decode_byte_from_lsb(
                decInfo->image_data);

        fwrite(&ch, 1, 1, decInfo->fptr_output);
    }

    return e_success;
}

/* Main decoding function */
Status do_decoding(DecodeInfo *decInfo)
{
    int extn_size;
    long file_size;

    if (open_decode_files(decInfo) == e_failure)
        return e_failure;

    printf("Files opened successfully\n");

    /* Skip BMP header */
    fseek(decInfo->fptr_stego_image, 54, SEEK_SET);

    if (decode_magic_string(decInfo) == e_failure)
    {
        printf("Magic string mismatch\n");
        fclose(decInfo->fptr_stego_image);
        return e_failure;
    }

    if (decode_extn_size(&extn_size, decInfo) == e_failure)
    {
        fclose(decInfo->fptr_stego_image);
        return e_failure;
    }

    printf("Extension size = %d\n", extn_size);

    if (decode_secret_file_extn(extn_size, decInfo) == e_failure)
    {
        fclose(decInfo->fptr_stego_image);
        return e_failure;
    }

    printf("Extension = %s\n", decInfo->extn_secret_file);

    if (decode_secret_file_size(&file_size, decInfo) == e_failure)
    {
        fclose(decInfo->fptr_stego_image);
        return e_failure;
    }

    printf("Secret file size = %ld\n", file_size);

    if (decode_secret_file_data(decInfo) == e_failure)
    {
        fclose(decInfo->fptr_stego_image);
        return e_failure;
    }

    printf("Decoding completed\n");

    fclose(decInfo->fptr_output);
    fclose(decInfo->fptr_stego_image);

    return e_success;
}
