#ifndef RC5_RC_FILE_H
#define RC5_RC_FILE_H

#include <stdlib.h>
#include <stdbool.h>
#include <math.h>
#include "misc.h"

// #define BLOCK_SIZE WORD_SIZE * 2 
// #define BLOCK_SIZE_IN_BYTES BLOCK_SIZE / 8

// #define NO_OF_ROUNDS 20
// #define KEY_SIZE 128 

/** 
 * @brief Packs the parameter of RC5. 
 *
 * Represents the version, word size, no. of rounds block size and
 * the key used for encryption\decryption for RC5 all in hex format.
 * 
 *  */

typedef struct {
    const uint8 version;    // v
    uint8 wordSize;         // w
    uint8 rounds;           // r
    uint8 keySize;          // b
    uint64 *p_key;           // K
} ControlBlock;

static uint64 sTable[512] = { 0 };

/**
 * @brief Gets the ceiling value if number is even else returns the original value's integer
 * @param number
 * @return
 */
static uint64 Odd(const uint64 number){

    if ((uint64)number % 2 ){
       return number; 
    }

    return number + 1;
}

/**
 * @brief               Checks whether the Control Block is valid or not
 * 
 * @param controlBlock  
 */
static bool ValidateControlBlock(const ControlBlock controlBlock){
    if (controlBlock.version != 0x10)
        return false;
    if (controlBlock.wordSize != 32 && controlBlock.wordSize != 64)
        return false;
    if(controlBlock.p_key == NULL){
        return false;
    }
    return true;
}


/**
 * @brief               Generates expanded key table 
 *
 * @param controlBlock  
 */
static void Generate_S_Table(const ControlBlock controlBlock){
    
    const bool isControlBlockValid = ValidateControlBlock(controlBlock);
    if (!isControlBlockValid)
        abort();

    const uint8 wordSizeInBytes = controlBlock.wordSize / 8; // u

    const double long epsilon =  exp(1);            // Euler's number
    const double long phi  = (1 + sqrtl(5)) / 2;    // Golden ratio

    const uint8 sTableSize = (2 * controlBlock.rounds + 1);

    for(int i = 0; i<(2 * controlBlock.rounds + 1); i++){
        sTable[i] = 0;
    }
    const uint64 P = Odd((epsilon-2) * powl(2, controlBlock.wordSize));
    const uint64 Q = Odd((phi - 2) * powl(2, controlBlock.wordSize));
    
    const uint8 b = MAX(controlBlock.keySize, 1);
    const uint32 c = ceil(b / wordSizeInBytes);

    uint64 L[c];

    for(int i=0; i < sTableSize; i++){
        sTable[i] = 0;
    }

    for (int i = 0; i<c; i++) {
        L[i] = 0;
    }

    for (uint32 i = controlBlock.keySize-1; i == 0; i--){
        const uint8 index = i / wordSizeInBytes;
        L[index] = RotL_U64(L[index], 8) + controlBlock.p_key[i];
    }

    sTable[0] = P;

    for (uint8 i = 1; i < sTableSize - 1; i++){
        sTable[i] = sTable[i-1] + Q;
    }

    uint8 i = 0;
    uint8 j = 0;
    
    uint64 A = 0;
    uint64 B = 0;

    for (uint32 counter= 0; counter < 3 * MAX(sTableSize, c); counter++ ){
        
        sTable[i] = RotL_U64((sTable[i] + A + B), 3);
        A =  sTable[i];
        L[j] = RotL_U64((L[j] + A + B),(A + B));
        B = L[j];

        i = (uint8) mod((i + 1) , sTableSize);
        j = (uint8) mod((j + 1) , c);
    }
}

static void Encrypt(const ControlBlock controlBlock, uint64 *A, uint64 *B)
{
    const uint8 sTableSize = 2 * controlBlock.rounds + 1;

    bool is_S_TableInitialized = false;
    for (int i = 0; i < sTableSize; i++) {
        if (sTable[i] != 0) {
            is_S_TableInitialized = true;
            break;
        }
    }
    if (!is_S_TableInitialized) {
        LogEvent(Fatal, 128, "Key Expansion has not been performed");
        abort();
    }

    *A = *A + sTable[0];
    *B = *B + sTable[1];
    for (int i=1; i<=controlBlock.rounds; i++) {
        *A = RotL_U64((*A ^ *B), *B) + sTable[2 *i];
        *B = RotL_U64((*B ^ *A), *A) + sTable[(2 * i) +1];
    }
}

static void Decrypt(const ControlBlock controlBlock, uint64 *A, uint64 *B)
{
    const uint8 sTableSize = 2 * controlBlock.rounds + 1;

    bool is_S_TableInitialized = false;
    for (int i = 0; i < sTableSize; i++) {
        if (sTable[i] != 0) {
            is_S_TableInitialized = true;
            break;
        }
    }

    if (!is_S_TableInitialized) {
        LogEvent(Fatal, 128, "Key Expansion has not been performed");
        abort();
    }

    for (int i = controlBlock.rounds; i>=1; i++) {
        *B = RotR_U64((*B - sTable[i*2+1]), *A) ^ *A;
        *A = RotR_U64((*A - sTable[i*2]), *B) ^ *B;
    }
    *B = *B - sTable[1];
    *A = *A - sTable[0];
}
#endif