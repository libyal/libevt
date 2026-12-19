/*
 * Tools export_handle type test program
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
#include <file_stream.h>
#include <memory.h>
#include <system_string.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "evt_test_libcerror.h"
#include "evt_test_macros.h"
#include "evt_test_memory.h"
#include "evt_test_unused.h"

#include "../evttools/evtinput.h"
#include "../evttools/export_handle.h"

/* Tests the export_handle_initialize function
 * Returns 1 if successful or 0 if not
 */
int evt_test_tools_export_handle_initialize(
      void )
{
	libcerror_error_t *error         = NULL;
	export_handle_t *export_handle   = NULL;
	int result                       = 0;

#if defined( HAVE_EVT_TEST_MEMORY )
	int number_of_malloc_fail_tests   = 1;
	int number_of_memset_fail_tests   = 1;
	int test_number                   = 0;
#endif

	/* Test regular cases
	 */
	result = export_handle_initialize(
	          &export_handle,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "export_handle",
	 export_handle );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_free(
	          &export_handle,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "export_handle",
	 export_handle );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = export_handle_initialize(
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

	export_handle   = (export_handle_t *) 0x12345678UL;

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	export_handle   = NULL;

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
		/* Test export_handle_initialize with malloc failing
		 */
		evt_test_malloc_attempts_before_fail = test_number;

		result = export_handle_initialize(
		          &export_handle,
		          &error );

		if( evt_test_malloc_attempts_before_fail != -1 )
		{
			evt_test_malloc_attempts_before_fail = -1;

			if( export_handle != NULL )
			{
				export_handle_free(
				 &export_handle,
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
			 "export_handle",
			 export_handle );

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
		/* Test export_handle_initialize with memset failing
		 */
		evt_test_memset_attempts_before_fail = test_number;

		result = export_handle_initialize(
		          &export_handle,
		          &error );

		if( evt_test_memset_attempts_before_fail != -1 )
		{
			evt_test_memset_attempts_before_fail = -1;

			if( export_handle != NULL )
			{
				export_handle_free(
				 &export_handle,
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
			 "export_handle",
			 export_handle );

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
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the export_handle_free function
 * Returns 1 if successful or 0 if not
 */
int evt_test_tools_export_handle_free(
      void )
{
	libcerror_error_t *error         = NULL;
	export_handle_t *export_handle   = NULL;
	int result                       = 0;

	/* Test error cases
	 */
	result = export_handle_free(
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
	result = export_handle_free(
	          &export_handle,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "export_handle",
	 export_handle );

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
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the export_handle_signal_abort function
 * Returns 1 if successful or 0 if not
 */
int evt_test_tools_export_handle_signal_abort(
      void )
{
	libcerror_error_t *error         = NULL;
	export_handle_t *export_handle   = NULL;
	int result                       = 0;

	/* Test error cases
	 */
	result = export_handle_signal_abort(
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
	result = export_handle_initialize(
	          &export_handle,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "export_handle",
	 export_handle );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_signal_abort(
	          export_handle,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = export_handle_free(
	          &export_handle,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "export_handle",
	 export_handle );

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
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the export_handle_get_event_log_key_name function
 * Returns 1 if successful or 0 if not
 */
int evt_test_tools_export_handle_get_event_log_key_name(
      void )
{
	const char *event_log_key_name = NULL;
	int result                      = 0;

	event_log_key_name = export_handle_get_event_log_key_name(
	                      EVTTOOLS_EVENT_LOG_TYPE_APPLICATION );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "event_log_key_name",
	 event_log_key_name );

	result = memory_compare(
	          event_log_key_name,
	          "Application",
	          11 );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	event_log_key_name = export_handle_get_event_log_key_name(
	                      EVTTOOLS_EVENT_LOG_TYPE_INTERNET_EXPLORER );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "event_log_key_name",
	 event_log_key_name );

	result = memory_compare(
	          event_log_key_name,
	          "Internet Explorer",
	          17 );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	event_log_key_name = export_handle_get_event_log_key_name(
	                      EVTTOOLS_EVENT_LOG_TYPE_SECURITY );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "event_log_key_name",
	 event_log_key_name );

	result = memory_compare(
	          event_log_key_name,
	          "Security",
	          8 );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	event_log_key_name = export_handle_get_event_log_key_name(
	                      EVTTOOLS_EVENT_LOG_TYPE_SYSTEM );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "event_log_key_name",
	 event_log_key_name );

	result = memory_compare(
	          event_log_key_name,
	          "System",
	          6 );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	event_log_key_name = export_handle_get_event_log_key_name(
	                      EVTTOOLS_EVENT_LOG_TYPE_WINDOWS_POWERSHELL );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "event_log_key_name",
	 event_log_key_name );

	result = memory_compare(
	          event_log_key_name,
	          "Windows PowerShell",
	          18 );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	event_log_key_name = export_handle_get_event_log_key_name(
	                      EVTTOOLS_EVENT_LOG_TYPE_UNKNOWN );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "event_log_key_name",
	 event_log_key_name );

	result = memory_compare(
	          event_log_key_name,
	          "(Unknown)",
	          9 );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the export_handle_get_event_type function
 * Returns 1 if successful or 0 if not
 */
int evt_test_tools_export_handle_get_event_type(
      void )
{
	const char *event_type_name = NULL;
	int result                    = 0;

	event_type_name = export_handle_get_event_type(
	                   LIBEVT_EVENT_TYPE_ERROR );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "event_type_name",
	 event_type_name );

	result = memory_compare(
	          event_type_name,
	          "Error event",
	          11 );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	event_type_name = export_handle_get_event_type(
	                   LIBEVT_EVENT_TYPE_WARNING );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "event_type_name",
	 event_type_name );

	result = memory_compare(
	          event_type_name,
	          "Warning event",
	          13 );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	event_type_name = export_handle_get_event_type(
	                   LIBEVT_EVENT_TYPE_INFORMATION );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "event_type_name",
	 event_type_name );

	result = memory_compare(
	          event_type_name,
	          "Information event",
	          17 );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	event_type_name = export_handle_get_event_type(
	                   LIBEVT_EVENT_TYPE_AUDIT_SUCCESS );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "event_type_name",
	 event_type_name );

	result = memory_compare(
	          event_type_name,
	          "Success Audit event",
	          19 );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	event_type_name = export_handle_get_event_type(
	                   LIBEVT_EVENT_TYPE_AUDIT_FAILURE );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "event_type_name",
	 event_type_name );

	result = memory_compare(
	          event_type_name,
	          "Failure Audit event",
	          19 );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	event_type_name = export_handle_get_event_type(
	                   (uint16_t) 0xffff );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "event_type_name",
	 event_type_name );

	result = memory_compare(
	          event_type_name,
	          "(Unknown)",
	          9 );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the export_handle_set_export_mode function
 * Returns 1 if successful or 0 if not
 */
int evt_test_tools_export_handle_set_export_mode(
      void )
{
	libcerror_error_t *error         = NULL;
	export_handle_t *export_handle   = NULL;
	int result                       = 0;

	/* Test error cases
	 */
	result = export_handle_set_export_mode(
	          NULL,
	          _SYSTEM_STRING( "items" ),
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

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "export_handle",
	 export_handle );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_set_export_mode(
	          export_handle,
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
	result = export_handle_set_export_mode(
	          export_handle,
	          _SYSTEM_STRING( "all" ),
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_set_export_mode(
	          export_handle,
	          _SYSTEM_STRING( "items" ),
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_set_export_mode(
	          export_handle,
	          _SYSTEM_STRING( "recovered" ),
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test unsupported values
	 */
	result = export_handle_set_export_mode(
	          export_handle,
	          _SYSTEM_STRING( "unsupported" ),
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = export_handle_free(
	          &export_handle,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "export_handle",
	 export_handle );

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
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the export_handle_set_ascii_codepage function
 * Returns 1 if successful or 0 if not
 */
int evt_test_tools_export_handle_set_ascii_codepage(
      void )
{
	libcerror_error_t *error         = NULL;
	export_handle_t *export_handle   = NULL;
	int result                       = 0;

	/* Test error cases
	 */
	result = export_handle_set_ascii_codepage(
	          NULL,
	          _SYSTEM_STRING( "ascii" ),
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

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "export_handle",
	 export_handle );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_set_ascii_codepage(
	          export_handle,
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
	result = export_handle_set_ascii_codepage(
	          export_handle,
	          _SYSTEM_STRING( "ascii" ),
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test unsupported values
	 */
	result = export_handle_set_ascii_codepage(
	          export_handle,
	          _SYSTEM_STRING( "unsupported" ),
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = export_handle_free(
	          &export_handle,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "export_handle",
	 export_handle );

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
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the export_handle_set_preferred_language_identifier function
 * Returns 1 if successful or 0 if not
 */
int evt_test_tools_export_handle_set_preferred_language_identifier(
      void )
{
	libcerror_error_t *error         = NULL;
	export_handle_t *export_handle   = NULL;
	int result                       = 0;

	/* Test error cases
	 */
	result = export_handle_set_preferred_language_identifier(
	          NULL,
	          _SYSTEM_STRING( "1033" ),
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

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "export_handle",
	 export_handle );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_set_preferred_language_identifier(
	          export_handle,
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
	result = export_handle_set_preferred_language_identifier(
	          export_handle,
	          _SYSTEM_STRING( "1033" ),
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases with unsupported values
	 */
	result = export_handle_set_preferred_language_identifier(
	          export_handle,
	          _SYSTEM_STRING( "unsupported" ),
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

	result = export_handle_set_preferred_language_identifier(
	          export_handle,
	          _SYSTEM_STRING( "4294967296" ),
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

	/* Clean up
	 */
	result = export_handle_free(
	          &export_handle,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "export_handle",
	 export_handle );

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
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the export_handle_set_event_log_type function
 * Returns 1 if successful or 0 if not
 */
int evt_test_tools_export_handle_set_event_log_type(
      void )
{
	libcerror_error_t *error         = NULL;
	export_handle_t *export_handle   = NULL;
	int result                       = 0;

	/* Test error cases
	 */
	result = export_handle_set_event_log_type(
	          NULL,
	          _SYSTEM_STRING( "system" ),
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

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "export_handle",
	 export_handle );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_set_event_log_type(
	          export_handle,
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
	result = export_handle_set_event_log_type(
	          export_handle,
	          _SYSTEM_STRING( "system" ),
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_set_event_log_type(
	          export_handle,
	          _SYSTEM_STRING( "security" ),
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_set_event_log_type(
	          export_handle,
	          _SYSTEM_STRING( "application" ),
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test unsupported values
	 */
	result = export_handle_set_event_log_type(
	          export_handle,
	          _SYSTEM_STRING( "unsupported" ),
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = export_handle_free(
	          &export_handle,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "export_handle",
	 export_handle );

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
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the export_handle_set_event_log_type_from_filename function
 * Returns 1 if successful or 0 if not
 */
int evt_test_tools_export_handle_set_event_log_type_from_filename(
      void )
{
	libcerror_error_t *error         = NULL;
	export_handle_t *export_handle   = NULL;
	int result                       = 0;

	/* Test error cases
	 */
	result = export_handle_set_event_log_type_from_filename(
	          NULL,
	          _SYSTEM_STRING( "SysEvent.Evt" ),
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

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "export_handle",
	 export_handle );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_set_event_log_type_from_filename(
	          export_handle,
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
	result = export_handle_set_event_log_type_from_filename(
	          export_handle,
	          _SYSTEM_STRING( "SysEvent.Evt" ),
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_set_event_log_type_from_filename(
	          export_handle,
	          _SYSTEM_STRING( "SecEvent.Evt" ),
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_set_event_log_type_from_filename(
	          export_handle,
	          _SYSTEM_STRING( "AppEvent.Evt" ),
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test unsupported values
	 */
	result = export_handle_set_event_log_type_from_filename(
	          export_handle,
	          _SYSTEM_STRING( "unsupported.evtx" ),
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = export_handle_free(
	          &export_handle,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "export_handle",
	 export_handle );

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
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the export_handle_set_software_registry_filename function
 * Returns 1 if successful or 0 if not
 */
int evt_test_tools_export_handle_set_software_registry_filename(
      void )
{
	libcerror_error_t *error         = NULL;
	export_handle_t *export_handle   = NULL;
	int result                       = 0;

	/* Test error cases
	 */
	result = export_handle_set_software_registry_filename(
	          NULL,
	          _SYSTEM_STRING( "SOFTWARE" ),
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

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "export_handle",
	 export_handle );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_set_software_registry_filename(
	          export_handle,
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
	result = export_handle_set_software_registry_filename(
	          export_handle,
	          _SYSTEM_STRING( "SOFTWARE" ),
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = export_handle_free(
	          &export_handle,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "export_handle",
	 export_handle );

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
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the export_handle_set_system_registry_filename function
 * Returns 1 if successful or 0 if not
 */
int evt_test_tools_export_handle_set_system_registry_filename(
      void )
{
	libcerror_error_t *error         = NULL;
	export_handle_t *export_handle   = NULL;
	int result                       = 0;

	/* Test error cases
	 */
	result = export_handle_set_system_registry_filename(
	          NULL,
	          _SYSTEM_STRING( "SYSTEM" ),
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

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "export_handle",
	 export_handle );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_set_system_registry_filename(
	          export_handle,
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
	result = export_handle_set_system_registry_filename(
	          export_handle,
	          _SYSTEM_STRING( "SYSTEM" ),
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = export_handle_free(
	          &export_handle,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "export_handle",
	 export_handle );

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
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the export_handle_set_registry_directory_name function
 * Returns 1 if successful or 0 if not
 */
int evt_test_tools_export_handle_set_registry_directory_name(
      void )
{
	libcerror_error_t *error         = NULL;
	export_handle_t *export_handle   = NULL;
	int result                       = 0;

	/* Test error cases
	 */
	result = export_handle_set_registry_directory_name(
	          NULL,
	          _SYSTEM_STRING( "registry" ),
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

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "export_handle",
	 export_handle );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_set_registry_directory_name(
	          export_handle,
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
	result = export_handle_set_registry_directory_name(
	          export_handle,
	          _SYSTEM_STRING( "registry" ),
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = export_handle_free(
	          &export_handle,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "export_handle",
	 export_handle );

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
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the export_handle_set_resource_files_path function
 * Returns 1 if successful or 0 if not
 */
int evt_test_tools_export_handle_set_resource_files_path(
      void )
{
	libcerror_error_t *error         = NULL;
	export_handle_t *export_handle   = NULL;
	int result                       = 0;

	/* Test error cases
	 */
	result = export_handle_set_resource_files_path(
	          NULL,
	          _SYSTEM_STRING( "resources" ),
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

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "export_handle",
	 export_handle );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_set_resource_files_path(
	          export_handle,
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
	result = export_handle_set_resource_files_path(
	          export_handle,
	          _SYSTEM_STRING( "resources" ),
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = export_handle_free(
	          &export_handle,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "export_handle",
	 export_handle );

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
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the export_handle_open_input function
 * Returns 1 if successful or 0 if not
 */
int evt_test_tools_export_handle_open_input(
      void )
{
	libcerror_error_t *error         = NULL;
	export_handle_t *export_handle   = NULL;
	int result                       = 0;

	/* Test error cases
	 */
	result = export_handle_open_input(
	          NULL,
	          _SYSTEM_STRING( "non_existing_input.evt" ),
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

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "export_handle",
	 export_handle );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_open_input(
	          export_handle,
	          _SYSTEM_STRING( "non_existing_input.evt" ),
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

	/* Clean up
	 */
	result = export_handle_free(
	          &export_handle,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "export_handle",
	 export_handle );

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
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the export_handle_close_input function
 * Returns 1 if successful or 0 if not
 */
int evt_test_tools_export_handle_close_input(
      void )
{
	libcerror_error_t *error         = NULL;
	export_handle_t *export_handle   = NULL;
	int result                       = 0;

	/* Test error cases
	 */
	result = export_handle_close_input(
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
	result = export_handle_initialize(
	          &export_handle,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "export_handle",
	 export_handle );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_close_input(
	          export_handle,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = export_handle_free(
	          &export_handle,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "export_handle",
	 export_handle );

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
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the evttools_system_string_copy_from_64_bit_in_decimal function
 * Returns 1 if successful or 0 if not
 */
int evt_test_tools_export_handle_copy_from_64_bit_in_decimal(
      void )
{
	libcerror_error_t *error    = NULL;
	uint64_t value_64bit        = 0;
	int result                  = 0;

	/* Test error cases
	 */
	result = evttools_system_string_copy_from_64_bit_in_decimal(
	          NULL,
	          0,
	          &value_64bit,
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

	result = evttools_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "123" ),
	          4,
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

	result = evttools_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "123" ),
	          (size_t) SSIZE_MAX + 1,
	          &value_64bit,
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
	result = evttools_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "123" ),
	          4,
	          &value_64bit,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EVT_TEST_ASSERT_EQUAL_UINT64(
	 "value_64bit",
	 value_64bit,
	 (uint64_t) 123 );

	/* Test error cases with unsupported values
	 */
	result = evttools_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "unsupported" ),
	          10,
	          &value_64bit,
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

	result = evttools_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "1234567890123456789012345" ),
	          26,
	          &value_64bit,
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
	 "export_handle_initialize",
	 evt_test_tools_export_handle_initialize );

	EVT_TEST_RUN(
	 "export_handle_free",
	 evt_test_tools_export_handle_free );

	EVT_TEST_RUN(
	 "export_handle_signal_abort",
	 evt_test_tools_export_handle_signal_abort );

	EVT_TEST_RUN(
	 "export_handle_get_event_log_key_name",
	 evt_test_tools_export_handle_get_event_log_key_name );

	EVT_TEST_RUN(
	 "export_handle_get_event_type",
	 evt_test_tools_export_handle_get_event_type );

	EVT_TEST_RUN(
	 "evttools_system_string_copy_from_64_bit_in_decimal",
	 evt_test_tools_export_handle_copy_from_64_bit_in_decimal );

	EVT_TEST_RUN(
	 "export_handle_set_export_mode",
	 evt_test_tools_export_handle_set_export_mode );

	EVT_TEST_RUN(
	 "export_handle_set_ascii_codepage",
	 evt_test_tools_export_handle_set_ascii_codepage );

	EVT_TEST_RUN(
	 "export_handle_set_preferred_language_identifier",
	 evt_test_tools_export_handle_set_preferred_language_identifier );

	EVT_TEST_RUN(
	 "export_handle_set_event_log_type",
	 evt_test_tools_export_handle_set_event_log_type );

	EVT_TEST_RUN(
	 "export_handle_set_event_log_type_from_filename",
	 evt_test_tools_export_handle_set_event_log_type_from_filename );

	EVT_TEST_RUN(
	 "export_handle_set_software_registry_filename",
	 evt_test_tools_export_handle_set_software_registry_filename );

	EVT_TEST_RUN(
	 "export_handle_set_system_registry_filename",
	 evt_test_tools_export_handle_set_system_registry_filename );

	EVT_TEST_RUN(
	 "export_handle_set_registry_directory_name",
	 evt_test_tools_export_handle_set_registry_directory_name );

	EVT_TEST_RUN(
	 "export_handle_set_resource_files_path",
	 evt_test_tools_export_handle_set_resource_files_path );

	EVT_TEST_RUN(
	 "export_handle_open_input",
	 evt_test_tools_export_handle_open_input );

	EVT_TEST_RUN(
	 "export_handle_close_input",
	 evt_test_tools_export_handle_close_input );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}