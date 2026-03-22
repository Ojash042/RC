
#ifndef RC5_MISC_FILE_H
#define RC5_MISC_FILE_H
#include <math.h>
#include <stdio.h>

#include "log.h"

#define MIN(a,keySize) ((a) < (keySize) ? (a) : (keySize))
#define MAX(a,keySize) ((a) > (keySize) ? (a) : (keySize))

#define ASSERT(a, b) ((a) == (b) ? ("true") :("false"))

typedef unsigned char  uint8;
typedef __uint16_t uint16; 
typedef __uint32_t uint32;
typedef __uint64_t uint64;

static void GroupCharacters_U64(const uint8* input,uint64* groupedValue)
{
	const size_t inputSize = strlen((char*) input);
	const size_t paddableChunkSize = inputSize % 8;
	const size_t completeChunks = (uint32) (inputSize  - (inputSize % 8));
	if (groupedValue == NULL) {
		const uint32 groupedValueSize  = (uint32)(strlen((char *)input)/ 8) + 2;
		groupedValue = malloc(sizeof(uint64) * groupedValueSize);
	}

	size_t counter = 0;
	for (size_t i =0; i<completeChunks; i+=8) {
		const uint64 a =	(uint64) input[i+0] << 56 | (uint64) input[i+1] << 48 |
							(uint64) input[i+2] << 40 | (uint64) input[i+3] << 32 |
							(uint64) input[i+4] << 24 | (uint64) input[i+5] << 16 |
							(uint64) input[i+6] << 8  | (uint64) input[i+7];
		groupedValue[counter] = a;
		counter++;
	}

	if (paddableChunkSize == 0)
		return;

	char remainingChunk[8] = {0};
	remainingChunk[7] = '\0';

	memcpy(remainingChunk, input+completeChunks, paddableChunkSize);
	groupedValue[counter] =  (uint64) remainingChunk;
}

static void GroupCharacters_U32(const uint8* input, uint64* groupedValue)
{
	const size_t inputSize = strlen((char*) input);
	const size_t paddableChunkSize = inputSize % 4;
	const size_t completeChunks = (uint32) (inputSize  - (inputSize % 4));
	if (groupedValue == NULL) {
		const uint32 groupedValueSize  = (uint32)(strlen((char *)input)/ 4) + 2;
		groupedValue = malloc(sizeof(uint64) * groupedValueSize);
	}

	size_t counter = 0;
	for (size_t i =0; i<completeChunks; i+=4) {
		const uint32 a = input[i] << 24 | input[i+1] << 16 | input[i+2] << 8  | input[i+3];
		groupedValue[counter] = a;
		counter++;
	}

	if (paddableChunkSize == 0)
		return;

	char remainingChunk[8] = {0};
	remainingChunk[7] = '\0';

	memcpy(remainingChunk, input+completeChunks, paddableChunkSize);
	groupedValue[counter] =  (uint64) remainingChunk;
}
static uint64 RotL_U64(const uint64 input, const size_t n)
{
	if (sizeof(n) > 64) {
		LogEvent(Fatal,128, "Cannot shift by %lld as it is too large", n);
		abort();
	}

	const uint64 rotatedBits = input >> (64 - n);
	const uint64 shiftedBits = (input << n);
	const uint64 temp = shiftedBits | rotatedBits;
	return temp;
}

static uint32 RotL_U32(const uint32 input,const size_t n)
{
	if (sizeof(n) > 32) {
		LogEvent(Fatal,128, "Cannot shift by %ld as it is too large", n);
		abort();
	}

	const uint32 rotatedBits = input >> (32 - n);
	const uint32 shiftedBits = (input << n);
	const uint32 temp = shiftedBits | rotatedBits;
	return temp;
}

static uint16 RotL_U16(const uint16 input,const size_t n)
{
	if (sizeof(n) > 16) {
		LogEvent(Fatal,128, "Cannot shift by %lld as it is too large", n);
		abort();
	}

	const uint16 rotatedBits = input >> (16 - n);
	const uint16 shiftedBits = (input << n);
	const uint16 temp = shiftedBits | rotatedBits;
	return temp;
}

static uint8 RotL_U8(const uint8 input, const size_t n)
{
	if (sizeof(n) > 8) {
		LogEvent(Fatal,128, "Cannot shift by %lld as it is too large", n);
		abort();
	}

	const uint8 rotatedBits = input >> (8 - n);
	const uint8 shiftedBits = (input << n);
	const uint8 temp = shiftedBits | rotatedBits;
	return temp;
}

static uint64 RotR_U64(const uint64 input,const size_t n)
{
	if (sizeof(n) > 64) {
		LogEvent(Fatal,128, "Cannot shift by %lld as it is too large", n);
		abort();
	}

	const uint64 shifted = input >> n;
	const uint64 rotatedBits = input << (64 -n);
	const uint64 result = (shifted | rotatedBits);
	return result;
}

static uint32 RotR_U32(const uint32 input,const size_t n)
{
	if (sizeof(n) > 32) {
		LogEvent(Fatal,128, "Cannot shift by %lld as it is too large", n);
		abort();
	}

	const uint32 shifted = input >> n;
	const uint32 rotatedBits = input << (32 -n);
	const uint32 result = (shifted | rotatedBits);
	return result;
}

static uint16 RotR_U16(const uint16 input,const size_t n)
{
	if (sizeof(n) > 16) {
		LogEvent(Fatal,128, "Cannot shift by %lld as it is too large", n);
		abort();
	}

	const uint16 shifted = input >> n;
	const uint16 rotatedBits = input << (16 -n);
	const uint16 result = (shifted | rotatedBits);
	return result;
}

static uint8 RotR_U8(const uint8 input,const size_t n)
{
	if (sizeof(n) > 8) {
		LogEvent(Fatal,128, "Cannot shift by %lld as it is too large", n);
		abort();
	}
	const uint8 shifted = input >> n;
	const uint8 rotatedBits = input << (8 -n);
	const uint8 result = (shifted | rotatedBits);
	return result;
}

static uint32 mod(const uint32 a, const uint32 b)
{
	return (a % b + b) % b;
}

#endif