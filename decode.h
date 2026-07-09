#ifndef DECODE_H
#define DECODE_H

#include <stdio.h>
#include "types.h"

#define MAX_DEC_FILE_SUFFIX 5
#define MAX_MAGIC_STRING 3

typedef struct _DecodeInfo
{
    /* Stego Image Info */
    char *stego_image_fname;
    FILE *fptr_stego_image;

    /* Output Secret File */
    char output_fname[20];
    FILE *fptr_output;

    /* Extension */
    char extn_secret_file[MAX_DEC_FILE_SUFFIX];

    /* Magic String */
    char magic_string[MAX_MAGIC_STRING];

    /* Secret File Size */
    long size_secret_file;

    /* Image Data Buffer */
    char image_data[32];

} DecodeInfo;


/* Read and validate CLA */
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo);

/* Open files */
Status open_decode_files(DecodeInfo *decInfo);

/* Perform decoding */
Status do_decoding(DecodeInfo *decInfo);

/* Decode Magic String */
Status decode_magic_string(DecodeInfo *decInfo);

/* Decode Extension Size */
Status decode_extn_size(int *size, DecodeInfo *decInfo);

/* Decode Extension */
Status decode_secret_file_extn(int size, DecodeInfo *decInfo);

/* Decode Secret File Size */
Status decode_secret_file_size(long *size, DecodeInfo *decInfo);

/* Decode Secret File Data */
Status decode_secret_file_data(DecodeInfo *decInfo);

/* Decode one character */
char decode_byte_from_lsb(char *image_buffer);

/* Decode one integer */
int decode_int_from_lsb(char *image_buffer);

#endif