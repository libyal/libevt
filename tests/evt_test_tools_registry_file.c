/*
 * Tools registry_file type test program
 *
 * Copyright (C) 2011-2026, Joachim Metz <joachim.metz@gmail.com>
 *
 * Refer to AUTHORS for acknowledgements.
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU Lesser General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */

#include <common.h>
#include <byte_stream.h>
#include <file_stream.h>
#include <memory.h>
#include <narrow_string.h>
#include <system_string.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "evt_test_libcerror.h"
#include "evt_test_macros.h"
#include "evt_test_memory.h"
#include "evt_test_unused.h"

#include "../evttools/registry_file.h"

/* Tests the registry_file_initialize function
 * Returns 1 if successful or 0 if not
 */
int evt_test_tools_registry_file_initialize(
     void )
{
	libcerror_error_t *error        = NULL;
	registry_file_t *registry_file  = NULL;
	int result                      = 0;

#if defined( HAVE_EVT_TEST_MEMORY )
	int number_of_malloc_fail_tests = 5;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = registry_file_initialize(
	          &registry_file,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "registry_file",
	 registry_file );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = registry_file_free(
	          &registry_file,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "registry_file",
	 registry_file );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = registry_file_initialize(
	          NULL,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	registry_file = (registry_file_t *) 0x12345678UL;

	result = registry_file_initialize(
	          &registry_file,
	          &error );

	registry_file = NULL;

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_EVT_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test registry_file_initialize with malloc failing
		 */
		evt_test_malloc_attempts_before_fail = test_number;

		result = registry_file_initialize(
		          &registry_file,
		          &error );

		if( evt_test_malloc_attempts_before_fail != -1 )
		{
			evt_test_malloc_attempts_before_fail = -1;

			if( registry_file != NULL )
			{
				registry_file_free(
				 &registry_file,
				 NULL );
			}
		}
		else
		{
			EVT_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			EVT_TEST_ASSERT_IS_NULL(
			 "registry_file",
			 registry_file );

			EVT_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
	for( test_number = 0;
	     test_number < number_of_memset_fail_tests;
	     test_number++ )
	{
		/* Test registry_file_initialize with memset failing
		 */
		evt_test_memset_attempts_before_fail = test_number;

		result = registry_file_initialize(
		          &registry_file,
		          &error );

		if( evt_test_memset_attempts_before_fail != -1 )
		{
			evt_test_memset_attempts_before_fail = -1;

			if( registry_file != NULL )
			{
				registry_file_free(
				 &registry_file,
				 NULL );
			}
		}
		else
		{
			EVT_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			EVT_TEST_ASSERT_IS_NULL(
			 "registry_file",
			 registry_file );

			EVT_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_EVT_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( registry_file != NULL )
	{
		registry_file_free(
		 &registry_file,
		 NULL );
	}
	return( 0 );
}

/* Tests the registry_file_free function
 * Returns 1 if successful or 0 if not
 */
int evt_test_tools_registry_file_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = registry_file_free(
	          NULL,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the registry_file_signal_abort function
 * Returns 1 if successful or 0 if not
 */
int evt_test_tools_registry_file_signal_abort(
      void )
{
	libcerror_error_t *error       = NULL;
	registry_file_t *registry_file = NULL;
	int result                     = 0;

	/* Test error cases
	 */
	result = registry_file_signal_abort(
	          NULL,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test regular cases
	 */
	result = registry_file_initialize(
	          &registry_file,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "registry_file",
	 registry_file );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = registry_file_signal_abort(
	          registry_file,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = registry_file_free(
	          &registry_file,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "registry_file",
	 registry_file );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( registry_file != NULL )
	{
		registry_file_free(
		 &registry_file,
		 NULL );
	}
	return( 0 );
}

/* Tests the registry_file_set_ascii_codepage function
 * Returns 1 if successful or 0 if not
 */
int evt_test_tools_registry_file_set_ascii_codepage(
      void )
{
	libcerror_error_t *error       = NULL;
	registry_file_t *registry_file = NULL;
	int result                     = 0;

	/* Test error cases
	 */
	result = registry_file_set_ascii_codepage(
	          NULL,
	          LIBREGF_CODEPAGE_WINDOWS_1252,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = registry_file_initialize(
	          &registry_file,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "registry_file",
	 registry_file );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = registry_file_set_ascii_codepage(
	          registry_file,
	          -1,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test regular cases
	 */
	result = registry_file_set_ascii_codepage(
	          registry_file,
	          LIBREGF_CODEPAGE_WINDOWS_1252,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = registry_file_free(
	          &registry_file,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "registry_file",
	 registry_file );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( registry_file != NULL )
	{
		registry_file_free(
		 &registry_file,
		 NULL );
	}
	return( 0 );
}

/* Tests the registry_file_open function
 * Returns 1 if successful or 0 if not
 */
int evt_test_tools_registry_file_open(
      void )
{
	libcerror_error_t *error       = NULL;
	registry_file_t *registry_file = NULL;
	int result                     = 0;

	/* Test error cases
	 */
	result = registry_file_open(
	          NULL,
	          _SYSTEM_STRING( "no-such-file" ),
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = registry_file_initialize(
	          &registry_file,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "registry_file",
	 registry_file );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = registry_file_open(
	          registry_file,
	          _SYSTEM_STRING( "no-such-file" ),
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = registry_file_free(
	          &registry_file,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "registry_file",
	 registry_file );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( registry_file != NULL )
	{
		registry_file_free(
		 &registry_file,
		 NULL );
	}
	return( 0 );
}

/* Tests the registry_file_close function
 * Returns 1 if successful or 0 if not
 */
int evt_test_tools_registry_file_close(
      void )
{
	libcerror_error_t *error       = NULL;
	registry_file_t *registry_file = NULL;
	int result                     = 0;

	/* Test error cases
	 */
	result = registry_file_close(
	          NULL,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test regular cases
	 */
	result = registry_file_initialize(
	          &registry_file,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "registry_file",
	 registry_file );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = registry_file_close(
	          registry_file,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = registry_file_free(
	          &registry_file,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "registry_file",
	 registry_file );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( registry_file != NULL )
	{
		registry_file_free(
		 &registry_file,
		 NULL );
	}
	return( 0 );
}

/* Tests the registry_file_get_key_by_path function
 * Returns 1 if successful or 0 if not
 */
int evt_test_tools_registry_file_get_key_by_path(
      void )
{
	libcerror_error_t *error       = NULL;
	libregf_key_t *key             = NULL;
	registry_file_t *registry_file = NULL;
	int result                     = 0;

	/* Test error cases
	 */
	result = registry_file_get_key_by_path(
	          NULL,
	          _SYSTEM_STRING( "ControlSet001\\Control" ),
	          21,
	          &key,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = registry_file_initialize(
	          &registry_file,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "registry_file",
	 registry_file );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = registry_file_get_key_by_path(
	          registry_file,
	          _SYSTEM_STRING( "ControlSet001\\Control" ),
	          21,
	          &key,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = registry_file_free(
	          &registry_file,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "registry_file",
	 registry_file );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( key != NULL )
	{
		libregf_key_free(
		 &key,
		 NULL );
	}
	if( registry_file != NULL )
	{
		registry_file_free(
		 &registry_file,
		 NULL );
	}
	return( 0 );
}

/* Helper to allocate an 8-byte aligned cell in a synthetic REGF hive bin
 * Returns the hbin-relative offset of the allocated cell
 */
uint32_t evt_test_regf_alloc_cell(
          uint8_t *hbin,
          uint32_t *cursor,
          uint32_t payload_size )
{
	uint32_t cell_offset = *cursor;
	uint32_t cell_size   = ( 4 + payload_size + 7 ) & ~7UL;
	uint32_t neg_size    = (uint32_t) ( -(int32_t) cell_size );

	byte_stream_copy_from_uint32_little_endian(
	 &( hbin[ cell_offset ] ),
	 neg_size );

	*cursor += cell_size;

	return( cell_offset );
}

/* Helper to write a named key ("nk") cell in a synthetic REGF hive bin
 * Returns the hbin-relative offset of the key cell
 */
uint32_t evt_test_regf_write_nk(
          uint8_t *hbin,
          uint32_t *cursor,
          const char *name,
          uint16_t flags,
          uint32_t parent_offset,
          uint32_t num_subkeys,
          uint32_t subkeys_list_offset,
          uint32_t num_values,
          uint32_t values_list_offset )
{
	size_t name_length   = narrow_string_length( name );
	uint32_t cell_offset = evt_test_regf_alloc_cell(
	                        hbin,
	                        cursor,
	                        (uint32_t) ( 76 + name_length ) );
	uint8_t *nk          = &( hbin[ cell_offset + 4 ] );

	nk[ 0 ] = 'n';
	nk[ 1 ] = 'k';
	byte_stream_copy_from_uint16_little_endian( &( nk[ 2 ] ), flags );
	byte_stream_copy_from_uint32_little_endian( &( nk[ 16 ] ), parent_offset );
	byte_stream_copy_from_uint32_little_endian( &( nk[ 20 ] ), num_subkeys );
	byte_stream_copy_from_uint32_little_endian( &( nk[ 28 ] ), subkeys_list_offset );
	byte_stream_copy_from_uint32_little_endian( &( nk[ 32 ] ), 0xffffffffUL );
	byte_stream_copy_from_uint32_little_endian( &( nk[ 36 ] ), num_values );
	byte_stream_copy_from_uint32_little_endian( &( nk[ 40 ] ), values_list_offset );
	byte_stream_copy_from_uint32_little_endian( &( nk[ 44 ] ), 0xffffffffUL );
	byte_stream_copy_from_uint32_little_endian( &( nk[ 48 ] ), 0xffffffffUL );
	byte_stream_copy_from_uint16_little_endian( &( nk[ 72 ] ), (uint16_t) name_length );

	if( memory_copy(
	     &( nk[ 76 ] ),
	     name,
	     name_length ) == NULL )
	{
		return( 0 );
	}
	return( cell_offset );
}

/* Helper to write a subkey list ("li") cell in a synthetic REGF hive bin
 * Returns the hbin-relative offset of the list cell
 */
uint32_t evt_test_regf_write_li(
          uint8_t *hbin,
          uint32_t *cursor,
          const uint32_t *offsets,
          uint16_t count )
{
	uint32_t cell_offset = evt_test_regf_alloc_cell(
	                        hbin,
	                        cursor,
	                        4 + ( (uint32_t) count * 4 ) );
	uint8_t *li          = &( hbin[ cell_offset + 4 ] );
	uint16_t index       = 0;

	li[ 0 ] = 'l';
	li[ 1 ] = 'i';
	byte_stream_copy_from_uint16_little_endian( &( li[ 2 ] ), count );

	for( index = 0;
	     index < count;
	     index++ )
	{
		byte_stream_copy_from_uint32_little_endian(
		 &( li[ 4 + ( index * 4 ) ] ),
		 offsets[ index ] );
	}
	return( cell_offset );
}

/* Helper to write an inline REG_DWORD value key ("vk") cell and single-entry value list
 * Returns the hbin-relative offset of the value list cell
 */
uint32_t evt_test_regf_write_dword_val_list(
          uint8_t *hbin,
          uint32_t *cursor,
          const char *name,
          uint32_t dword_value )
{
	size_t name_length = narrow_string_length( name );
	uint32_t vk_offset = evt_test_regf_alloc_cell(
	                      hbin,
	                      cursor,
	                      (uint32_t) ( 20 + name_length ) );
	uint32_t vl_offset = evt_test_regf_alloc_cell(
	                      hbin,
	                      cursor,
	                      4 );
	uint8_t *vk        = &( hbin[ vk_offset + 4 ] );

	vk[ 0 ] = 'v';
	vk[ 1 ] = 'k';
	byte_stream_copy_from_uint16_little_endian( &( vk[ 2 ] ), (uint16_t) name_length );
	byte_stream_copy_from_uint32_little_endian( &( vk[ 4 ] ), 0x80000004UL );
	byte_stream_copy_from_uint32_little_endian( &( vk[ 8 ] ), dword_value );
	byte_stream_copy_from_uint32_little_endian( &( vk[ 12 ] ), 4 );
	byte_stream_copy_from_uint16_little_endian( &( vk[ 16 ] ), 1 );

	if( memory_copy(
	     &( vk[ 20 ] ),
	     name,
	     name_length ) == NULL )
	{
		return( 0 );
	}
	byte_stream_copy_from_uint32_little_endian(
	 &( hbin[ vl_offset + 4 ] ),
	 vk_offset );

	return( vl_offset );
}

/* Writes a minimal synthetic REGF SYSTEM hive file
 * Returns 1 if successful or 0 if not
 */
int evt_test_tools_registry_file_write_hive(
     const char *filename,
     const char *root_name,
     uint32_t current_control_set )
{
	uint8_t hive[ 8192 ];
	uint32_t base_children[ 3 ];
	uint32_t cs_children[ 1 ];

	FILE *file_stream    = NULL;
	uint8_t *hbin        = NULL;
	uint32_t base_li     = 0;
	uint32_t base_nk     = 0;
	uint32_t checksum    = 0;
	uint32_t control_nk  = 0;
	uint32_t cs1_li      = 0;
	uint32_t cs1_nk      = 0;
	uint32_t cs2_nk      = 0;
	uint32_t cursor      = 0x20;
	uint32_t cur_vl      = 0;
	uint32_t free_size   = 0;
	uint32_t root_li     = 0;
	uint32_t root_nk     = 0;
	uint32_t select_nk   = 0;
	uint32_t word_value  = 0;
	size_t offset        = 0;

	if( memory_set(
	     hive,
	     0,
	     sizeof( hive ) ) == NULL )
	{
		return( 0 );
	}
	/* REGF file header
	 */
	hive[ 0 ] = 'r';
	hive[ 1 ] = 'e';
	hive[ 2 ] = 'g';
	hive[ 3 ] = 'f';
	byte_stream_copy_from_uint32_little_endian( &( hive[ 4 ] ), 1 );
	byte_stream_copy_from_uint32_little_endian( &( hive[ 8 ] ), 1 );
	byte_stream_copy_from_uint32_little_endian( &( hive[ 20 ] ), 1 );
	byte_stream_copy_from_uint32_little_endian( &( hive[ 24 ] ), 5 );
	byte_stream_copy_from_uint32_little_endian( &( hive[ 36 ] ), 0x20 );
	byte_stream_copy_from_uint32_little_endian( &( hive[ 40 ] ), 0x1000 );

	for( offset = 0;
	     offset < 508;
	     offset += 4 )
	{
		byte_stream_copy_to_uint32_little_endian(
		 &( hive[ offset ] ),
		 word_value );

		checksum ^= word_value;
	}
	byte_stream_copy_from_uint32_little_endian( &( hive[ 508 ] ), checksum );

	/* Hive bin header at offset 4096
	 */
	hbin      = &( hive[ 4096 ] );
	hbin[ 0 ] = 'h';
	hbin[ 1 ] = 'b';
	hbin[ 2 ] = 'i';
	hbin[ 3 ] = 'n';
	byte_stream_copy_from_uint32_little_endian( &( hbin[ 4 ] ), 0 );
	byte_stream_copy_from_uint32_little_endian( &( hbin[ 8 ] ), 0x1000 );

	/* Reserve root key at 0x20 first, then fill subkeys
	 */
	root_nk = evt_test_regf_write_nk(
	           hbin,
	           &cursor,
	           root_name,
	           0x002c,
	           0xffffffffUL,
	           1,
	           0xffffffffUL,
	           0,
	           0xffffffffUL );

	base_nk = evt_test_regf_write_nk(
	           hbin,
	           &cursor,
	           "Base",
	           0x0020,
	           root_nk,
	           3,
	           0xffffffffUL,
	           0,
	           0xffffffffUL );

	cur_vl = evt_test_regf_write_dword_val_list(
	          hbin,
	          &cursor,
	          "Current",
	          current_control_set );

	select_nk = evt_test_regf_write_nk(
	             hbin,
	             &cursor,
	             "Select",
	             0x0020,
	             base_nk,
	             0,
	             0xffffffffUL,
	             1,
	             cur_vl );

	cs1_nk = evt_test_regf_write_nk(
	          hbin,
	          &cursor,
	          "ControlSet001",
	          0x0020,
	          base_nk,
	          1,
	          0xffffffffUL,
	          0,
	          0xffffffffUL );

	control_nk = evt_test_regf_write_nk(
	              hbin,
	              &cursor,
	              "Control",
	              0x0020,
	              cs1_nk,
	              0,
	              0xffffffffUL,
	              0,
	              0xffffffffUL );

	cs_children[ 0 ] = control_nk;
	cs1_li           = evt_test_regf_write_li(
	                    hbin,
	                    &cursor,
	                    cs_children,
	                    1 );

	byte_stream_copy_from_uint32_little_endian( &( hbin[ cs1_nk + 4 + 28 ] ), cs1_li );

	cs2_nk = evt_test_regf_write_nk(
	          hbin,
	          &cursor,
	          "ControlSet002",
	          0x0020,
	          base_nk,
	          0,
	          0xffffffffUL,
	          0,
	          0xffffffffUL );

	base_children[ 0 ] = select_nk;
	base_children[ 1 ] = cs1_nk;
	base_children[ 2 ] = cs2_nk;
	base_li            = evt_test_regf_write_li(
	                      hbin,
	                      &cursor,
	                      base_children,
	                      3 );

	byte_stream_copy_from_uint32_little_endian( &( hbin[ base_nk + 4 + 28 ] ), base_li );

	cs_children[ 0 ] = base_nk;
	root_li          = evt_test_regf_write_li(
	                    hbin,
	                    &cursor,
	                    cs_children,
	                    1 );

	byte_stream_copy_from_uint32_little_endian( &( hbin[ root_nk + 4 + 28 ] ), root_li );

	/* Remaining free space cell in hbin
	 */
	free_size = 4096 - cursor;
	byte_stream_copy_from_uint32_little_endian( &( hbin[ cursor ] ), free_size );

	file_stream = fopen(
	               filename,
	               "wb" );

	if( file_stream == NULL )
	{
		return( 0 );
	}
	fwrite(
	 hive,
	 1,
	 sizeof( hive ),
	 file_stream );

	fclose(
	 file_stream );

	return( 1 );
}

/* Tests registry_file end-to-end with synthetic REGF hives
 * Returns 1 if successful or 0 if not
 */
int evt_test_tools_registry_file_with_hive(
     void )
{
	const system_character_t *hive_filename = _SYSTEM_STRING( "evt_test_system.hive" );
	libcerror_error_t *error                = NULL;
	libregf_key_t *key                      = NULL;
	registry_file_t *registry_file          = NULL;
	int result                              = 0;

	/* Test $$$PROTO.HIV root with Current=1 (ControlSet001)
	 */
	result = evt_test_tools_registry_file_write_hive(
	          "evt_test_system.hive",
	          "$$$PROTO.HIV",
	          1 );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = registry_file_initialize(
	          &registry_file,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = registry_file_open(
	          registry_file,
	          hive_filename,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open when already open
	 */
	result = registry_file_open(
	          registry_file,
	          hive_filename,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test retrieving key by path and missing key
	 */
	result = registry_file_get_key_by_path(
	          registry_file,
	          _SYSTEM_STRING( "ControlSet001\\Control" ),
	          21,
	          &key,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "key",
	 key );

	libregf_key_free(
	 &key,
	 NULL );

	result = registry_file_get_key_by_path(
	          registry_file,
	          _SYSTEM_STRING( "NoSuchKey" ),
	          9,
	          &key,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = registry_file_close(
	          registry_file,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = registry_file_free(
	          &registry_file,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test CMI-CreateHive root with Current=2 (ControlSet002)
	 */
	result = evt_test_tools_registry_file_write_hive(
	          "evt_test_system.hive",
	          "CMI-CreateHive{00000000-0000-0000-0000-000000000000}",
	          2 );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = registry_file_initialize(
	          &registry_file,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = registry_file_open(
	          registry_file,
	          hive_filename,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = registry_file_close(
	          registry_file,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = registry_file_free(
	          &registry_file,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test CsiTool-CreateHive root with Current=99 (fallback to ControlSet001)
	 */
	result = evt_test_tools_registry_file_write_hive(
	          "evt_test_system.hive",
	          "CsiTool-CreateHive-{00000000-0000-0000-0000-000000000000}",
	          99 );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = registry_file_initialize(
	          &registry_file,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = registry_file_open(
	          registry_file,
	          hive_filename,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = registry_file_close(
	          registry_file,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = registry_file_free(
	          &registry_file,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	remove(
	 "evt_test_system.hive" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( key != NULL )
	{
		libregf_key_free(
		 &key,
		 NULL );
	}
	if( registry_file != NULL )
	{
		registry_file_free(
		 &registry_file,
		 NULL );
	}
	remove(
	 "evt_test_system.hive" );

	return( 0 );
}

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc EVT_TEST_ATTRIBUTE_UNUSED,
     wchar_t * const argv[] EVT_TEST_ATTRIBUTE_UNUSED )
#else
int main(
     int argc EVT_TEST_ATTRIBUTE_UNUSED,
     char * const argv[] EVT_TEST_ATTRIBUTE_UNUSED )
#endif
{
	EVT_TEST_UNREFERENCED_PARAMETER( argc )
	EVT_TEST_UNREFERENCED_PARAMETER( argv )

	EVT_TEST_RUN(
	 "registry_file_initialize",
	 evt_test_tools_registry_file_initialize );

	EVT_TEST_RUN(
	 "registry_file_free",
	 evt_test_tools_registry_file_free );

	EVT_TEST_RUN(
	 "registry_file_signal_abort",
	 evt_test_tools_registry_file_signal_abort );

	EVT_TEST_RUN(
	 "registry_file_set_ascii_codepage",
	 evt_test_tools_registry_file_set_ascii_codepage );

	EVT_TEST_RUN(
	 "registry_file_open",
	 evt_test_tools_registry_file_open );

	EVT_TEST_RUN(
	 "registry_file_close",
	 evt_test_tools_registry_file_close );

	EVT_TEST_RUN(
	 "registry_file_get_key_by_path",
	 evt_test_tools_registry_file_get_key_by_path );

	EVT_TEST_RUN(
	 "registry_file_with_hive",
	 evt_test_tools_registry_file_with_hive );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}

