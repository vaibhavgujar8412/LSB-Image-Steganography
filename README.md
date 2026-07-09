# LSB Based File Steganography in C

## 📌 Project Overview

This project implements **Least Significant Bit (LSB) Image Steganography** using the C programming language.

The application hides a secret file inside a **BMP image** without causing any noticeable changes to the image. The hidden file can later be extracted perfectly using the decoding process.

The project currently supports the following secret file types:

- `.txt`
- `.pdf`
- `.zip`

---

## 📖 What is Steganography?

Steganography is the technique of hiding secret information inside another file in such a way that the existence of the secret information is concealed.

In this project:

- **Cover File:** BMP Image (`beautiful.bmp`)
- **Secret File:** Text, PDF, or ZIP file
- **Output File:** Stego Image (`stego.bmp`)

The secret data is hidden by modifying the **Least Significant Bit (LSB)** of each image byte.

---

## 🧠 Why BMP Image?

BMP images are used because:

- BMP files are uncompressed.
- Pixel data can be directly modified.
- Changing the Least Significant Bit changes the pixel value by only 1, which is not visible to the human eye.

---

## 🎯 Project Objectives

- Hide secret files inside a BMP image.
- Preserve the original appearance of the image.
- Recover the hidden file without any data loss.
- Support multiple file formats.

---

# ✨ Features

- Encode secret data into a BMP image.
- Decode secret data from the BMP image.
- Supports:
  - Text files (.txt)
  - PDF files (.pdf)
  - ZIP files (.zip)
- Preserves the first 54 bytes of the BMP header.
- Uses binary file handling.
- Uses bit manipulation techniques.

---

# 🏗️ Project Structure

```text
LSB_STEGANOGRAPHY/
│
├── beautiful.bmp
├── common.h
├── encode.c
├── encode.h
├── decode.c
├── decode.h
├── test_encode.c
├── types.h
├── secret.txt
├── report.pdf
├── README.md
└── .gitignore
```

---

# 📂 File Description

## 1. common.h

Contains the magic string.

```c
#define MAGIC_STRING "#*"
```

The magic string is used to identify whether the image contains hidden data or not.

---

## 2. types.h

Contains user-defined data types:

- Status
- Operation Type
- Unsigned Integer

---

## 3. encode.h

Contains:

- EncodeInfo structure
- Function declarations
- Buffer sizes
- Encoding-related macros

---

## 4. encode.c

Contains the complete implementation of:

- Opening files
- Capacity checking
- Copying BMP header
- Encoding magic string
- Encoding extension
- Encoding file size
- Encoding secret data
- Copying remaining image data

---

## 5. decode.h

Contains:

- DecodeInfo structure
- Function declarations for decoding.

---

## 6. decode.c

Contains implementation of:

- Opening stego image
- Decoding magic string
- Decoding extension
- Decoding file size
- Recovering secret file

---

## 7. test_encode.c

Main driver file.

Responsible for:

- Parsing command line arguments
- Calling encode/decode functions
- Displaying success/failure messages

---

# ⚙️ Working Principle

## Encoding Process

### Step 1

Open:

- Source BMP image
- Secret file
- Output stego image

---

### Step 2

Copy the first 54 bytes of the BMP image.

These bytes contain:

- File signature
- Width
- Height
- Color information
- Pixel data offset

Changing these bytes may corrupt the image.

---

### Step 3

Encode the magic string.

```
#*
```

---

### Step 4

Encode secret file extension size.

Example:

```
.pdf
```

Length:

```
4
```

---

### Step 5

Encode file extension.

```
.pdf
```

---

### Step 6

Encode secret file size.

Example:

```
105369 bytes
```

---

### Step 7

Encode secret file data.

Each character/byte of the secret file is hidden using:

```
1 secret byte = 8 image bytes
```

---

### Step 8

Copy the remaining image data.

---

# 🔓 Decoding Process

### Step 1

Skip the first 54 bytes.

---

### Step 2

Decode the magic string.

If:

```
#*
```

matches, continue decoding.

---

### Step 3

Decode extension size.

---

### Step 4

Decode file extension.

Example:

```
.pdf
```

---

### Step 5

Decode secret file size.

---

### Step 6

Create output file.

Example:

```
output.pdf
```

---

### Step 7

Decode secret file data and write it into the output file.

---

# 🔍 LSB Encoding Example

Suppose:

```text
Character : A
ASCII     : 65
Binary    : 01000001
```

Image bytes:

```text
10010110
10101100
11100011
10001110
11001010
10011101
11110010
11000111
```

After encoding:

```text
10010110
10101101
11100010
10001110
11001010
10011100
11110010
11000111
```

Only the Least Significant Bit is modified.

---

# 📊 Capacity Calculation

Image capacity:

```text
Width × Height × 3
```

For:

```text
1024 × 768 BMP
```

Capacity:

```text
1024 × 768 × 3
= 2359296 bytes
```

Maximum secret file size:

```text
2359296 / 8
≈ 294912 bytes
≈ 288 KB
```

---

# 🖥️ Compilation

```bash
gcc test_encode.c encode.c decode.c -o a.out
```

---

# 🚀 Execution

## Encoding Text File

```bash
./a.out -e beautiful.bmp secret.txt
```

---

## Encoding PDF File

```bash
./a.out -e beautiful.bmp report.pdf
```

---

## Encoding ZIP File

```bash
./a.out -e beautiful.bmp files.zip
```

---

## Decoding

```bash
./a.out -d stego.bmp
```

---

# Sample Output

## Encoding

```text
Selected Encoding
Read and validate encode args successful
Started Encoding
Opened files successfully
Copied BMP header successfully
Encoded magic string successfully
Encoded file extension successfully
Encoded secret file size
Encoded secret file data successfully
Encoding completed successfully
```

---

## Decoding

```text
Selected Decoding
Read and validate decode args successful
Started Decoding
Magic string matched
Extension = .pdf
Secret file size = 105369
Decoding completed successfully
```

---

# 💡 Concepts Used

- File Handling
- Binary File Operations
- Bit Manipulation
- Structures
- Pointers
- Command Line Arguments
- Header Files
- Modular Programming

---

# 🛠️ Future Improvements

- Password protection
- AES encryption before encoding
- Support for PNG images
- GUI using Qt
- Hide multiple files in one image
- Compression before encoding

---

# 📚 Applications

- Secure communication
- Digital watermarking
- Copyright protection
- Data hiding
- Confidential document transfer

---

# 👨‍💻 Author

**Vaibhav Mahendra Gujar**

Final Year Engineering Student

Interested in:

- Embedded Systems
- Embedded C
- Linux
- Device Drivers
- Qt Development

---

# ⭐ If you found this project useful, please give it a star on GitHub.
