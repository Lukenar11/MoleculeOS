; 
; brief: Defines status-codes and a status type.
; 
; copyright: Copyright (c) 2026 Lukenar11 (Luke Matthes)
; license:   https://github.com/Lukenar11/MoleculeOS/blob/main/LICENSE
; author:    Lukenar11 (Luke Matthes)
; 
; note: It's a alternative for exceptions.
; 


%ifndef STATUS_ASM
%define STATUS_ASM

%define SUCCESS   0x00000000
%define EMPTY     0x00000001
%define TIMEOUT   0x00000002
%define CORRUPTED 0x00000003
%define FULL      0x00000004
%define EXHAUSTED 0x00000005

%define GREATER_THAN 0x10000000
%define LESS_THAN    0x10000001
%define EQUAL_TO     0x10000002

%define INVALID_PARAMETER     0x20000000
%define INVALID_POINTER       0x20000001
%define NULL_POINTER          0x20000002
%define UNSUPPORTED_OPERATION 0x20000003

%define TOO_SMALL     0x30000000
%define TOO_LARGE     0x30000001
%define OUT_OF_MEMORY 0x30000002
%define OUT_OF_BOUNDS 0x30000003
%define OVERFLOW      0x30000004
%define UNDERFLOW     0x30000005

%define NOT_FOUND      0x40000000
%define ALREADY_EXISTS 0x40000001
%define NO_DEVICE      0x40000002
%define INTERNAL_ERROR 0x40000003
%define IO_ERROR       0x40000004
%define DEVICE_FAULT   0x40000005

%endif ; STATUS_ASM
