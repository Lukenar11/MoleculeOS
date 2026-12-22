/**
 * @brief Defines a smal C runtime for the compiler.
 *
 * @copyright Copyright (c) 2026 Lukenar11 (Luke Matthes)
 * @license:  https://github.com/Lukenar11/MoleculeOS/blob/main/LICENSE
 * @author    Lukenar11 (Luke Matthes)
 *
 * @note Don't use this code, it's only for the compiler.
 */


#ifndef COMPILER_C_RUNTIME_LIBRARY
#define COMPILER_C_RUNTIME_LIBRARY

/**
 * @brief Declares a parameter as input variable that 
 *        is supposed to be modified after use.
 * 
 * @note This is only documentation for the developer and 
 *       doesn't chance anything in the logic or mutability.
 */
#define _INOUT_


/**
 * @brief Declares a parameter as output variable.
 * 
 * @note This is only documentation for the developer and 
 *       doesn't chance anything in the logic or mutability.
 */
#define _OUT_


/**
 * @brief Declares a parameter as input variable.
 * 
 * @note This is only documentation for the developer and 
 *       doesn't chance anything in the logic or mutability.
 */
#define _IN_


/**
 * @brief Declares a function or method as public.
 * 
 * @note This is only documentation for the developer and 
 *       doesn't chance anything in the logic or mutability.
 */
#define _API_


/**
 * @brief Declares a function as public and C-API.
 * 
 * @note This is only documentation for the developer and 
 *       doesn't chance anything in the logic or mutability.
 */
#define _C_API_


typedef unsigned char uint8_t;
typedef unsigned int  uint32_t;
typedef signed int    int32_t;

typedef char char_t;
typedef void anyptr_t;

#ifdef _ARCHITECTURE_I386_
typedef uint32_t size_t;
#else
#   error Architecture is not supported!
#endif

typedef anyptr_t void_t;


/**
 * @brief Copys a memory block with a specific byte size.
 *
 * @param destination pointer to the destination memory block
 * @param source      pointer to the source memory block
 * @param byte_size   memory block byte byte size
 *
 * @return pointer to the destination memory block
 */
_API_ 
anyptr_t* 
memcpy(_IN_ anyptr_t* destination, 
       _IN_ const anyptr_t* source, 
       _IN_ uint32_t byte_size);


/**
 * @brief Copys a memory block with a specific byte size and 
 *        alows backward copying.
 *
 * @param destination pointer to the destination memory block
 * @param source      pointer to the source memory block
 * @param byte_size   memory block byte size
 *
 * @return pointer to the destination memory block
 */
_API_ 
anyptr_t* 
memmove(_IN_ anyptr_t* destination,
        _IN_ const anyptr_t* source, 
        _IN_ uint32_t byte_size);


/**
 * @brief Fils a memory block with 
 *        a specific byte size with a specific value.
 *
 * @param destination pointer to the memory block
 * @param value       value with which the memory block 
 *                    has to be filed
 * @param byte_size   memory block byte byte size
 *
 * @return pointer to the memory block
 */
_API_ 
anyptr_t* 
memset(_IN_ anyptr_t* destination, 
       _IN_ int32_t value, 
       _IN_ uint32_t byte_size);


/**
 * @brief Compares the values in two diffenent memory blocks 
 *        with a specific byte size.
 *
 * @param a         pointer to destination memory block a
 * @param b         pointer to source memory block b
 * @param byte_size memory block byte size
 *
 * @return pointer to destination memory block a
 */
_API_ 
int32_t 
memcmp(_IN_ const anyptr_t* a, 
       _IN_ const anyptr_t* b, 
       _IN_ uint32_t byte_size);


/**
 * @brief Compares 2 different strings.
 * 
 * @param string_a pointer to string a.
 * @param string_b pointer to string b.
 */
_API_ 
void_t 
strcpy(_IN_ char_t* destination, 
       _IN_ const char_t* source);


/**
 * @brief Copys the content of a string part in another string.
 * 
 * @note The destination buffer must be at least `byte_size` bytes long.
 * 
 * @param destination pointer to destination string
 * @param source      pointer to source string
 * @param byte_size   string part char size
 */
_API_ 
void_t 
strncpy(_IN_ char_t* destination, 
        _IN_ const char_t* source, 
        _IN_ uint32_t byte_size);


/**
 * @brief Gets the length of a string.
 * 
 * @param string the string for the length calculation.
 * 
 * @return the length of `string`.
 */
_API_ 
uint32_t
strlen(_IN_ const char_t* string);


/**
 * @brief Compares 2 different strings.
 * 
 * @param string_a pointer to string a.
 * @param string_b pointer to string b.
 * 
 * @retval `-1` 
 *          If `string_a` is less then `string_b`.
 * 
 * @retval `1` 
 *          If `string_a` is greater then `string_b`.
 * 
 * @retval `0`
 *          If `string_a` and `string_b` are identical.
 */
_API_ 
int32_t 
strcmp(_IN_ const char_t* string_a, 
       _IN_ const char_t* string_b);


/**
 * @brief Finds a specific symbol in a string and returns the position.
 * 
 * @param string     the string to search
 * @param symbol     the symbol to search for
 * 
 * @retval pointer to the founded char
 * @retval `NULL` if `symbol` not found
 */
_API_ 
const 
char_t* 
strchr(_IN_ const char_t* string, 
       _IN_ int32_t symbol);


#endif // COMPILER_C_RUNTIME_LIBRARY
