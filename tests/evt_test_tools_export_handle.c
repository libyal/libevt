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
	libcerror_error_t *error        = NULL;
	export_handle_t *export_handle  = NULL;
	int result                      = 0;

#if defined( HAVE_EVT_TEST_MEMORY )
	int number_of_malloc_fail_tests = 15;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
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
	const char *event_log_key_name  = NULL;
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
	const char *event_type_name   = NULL;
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

/* Tests the export_handle_print_message function
 * Returns 1 if successful or 0 if not
 */
int evt_test_tools_export_handle_print_message(
      void )
{
	libcerror_error_t *error         = NULL;
	export_handle_t *export_handle   = NULL;
	message_string_t *message_string = NULL;
	int result                       = 0;

	/* Test error cases
	 */
	result = export_handle_print_message(
	          NULL,
	          NULL,
	          0,
	          NULL,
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

	result = export_handle_print_message(
	          export_handle,
	          NULL,
	          0,
	          NULL,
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

	result = message_string_initialize(
	          &message_string,
	          0x00000001UL,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "message_string",
	 message_string );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_print_message(
	          export_handle,
	          NULL,
	          0,
	          message_string,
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

	result = message_string_free(
	          &message_string,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "message_string",
	 message_string );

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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( message_string != NULL )
	{
		message_string_free(
		 &message_string,
		 NULL );
	}
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the export_handle_print_message_string function
 * Returns 1 if successful or 0 if not
 */
int evt_test_tools_export_handle_print_message_string(
      void )
{
	libcerror_error_t *error        = NULL;
	export_handle_t *export_handle  = NULL;
	system_character_t string[ 8 ]  = {
		'\r', '\r', '\r', '\r', 0, 0, 0, 0 };
	system_character_t last_character = 0;
	size_t string_index               = 0;
	int result                       = 0;

	/* Test error cases
	 */
	result = export_handle_print_message_string(
	          NULL,
	          string,
	          4,
	          &string_index,
	          &last_character,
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

	result = export_handle_print_message_string(
	          export_handle,
	          NULL,
	          4,
	          &string_index,
	          &last_character,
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

	result = export_handle_print_message_string(
	          export_handle,
	          string,
	          4,
	          NULL,
	          &last_character,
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

	result = export_handle_print_message_string(
	          export_handle,
	          string,
	          4,
	          &string_index,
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
	string_index = 0;

	result = export_handle_print_message_string(
	          export_handle,
	          string,
	          4,
	          &string_index,
	          &last_character,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EVT_TEST_ASSERT_EQUAL_SIZE(
	 "string_index",
	 string_index,
	 (size_t) 4 );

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

/* Tests the export_handle_print_value_string function
 * Returns 1 if successful or 0 if not
 */
int evt_test_tools_export_handle_print_value_string(
      void )
{
	libcerror_error_t *error        = NULL;
	export_handle_t *export_handle  = NULL;
	system_character_t string[ 8 ]  = {
		'\r', '\r', '\r', '\r', 0, 0, 0, 0 };
	system_character_t last_character = 0;
	int result                       = 0;

	/* Test error cases
	 */
	result = export_handle_print_value_string(
	          NULL,
	          NULL,
	          0,
	          string,
	          4,
	          &last_character,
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

	result = export_handle_print_value_string(
	          export_handle,
	          NULL,
	          0,
	          NULL,
	          4,
	          &last_character,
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

	result = export_handle_print_value_string(
	          export_handle,
	          NULL,
	          0,
	          string,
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

	/* Test regular cases
	 */
	result = export_handle_print_value_string(
	          export_handle,
	          NULL,
	          0,
	          string,
	          4,
	          &last_character,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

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

/* Tests the export_handle_export_recovered_records function
 * Returns 1 if successful or 0 if not
 */
int evt_test_tools_export_handle_export_recovered_records(
      void )
{
	libcerror_error_t *error       = NULL;
	export_handle_t *export_handle = NULL;
	libevt_file_t *file            = NULL;
	int result                     = 0;

	/* Test error cases
	 */
	result = export_handle_export_recovered_records(
	          NULL,
	          NULL,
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

	result = export_handle_export_recovered_records(
	          export_handle,
	          NULL,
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
	result = libevt_file_initialize(
	          &file,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "file",
	 file );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_export_recovered_records(
	          export_handle,
	          file,
	          NULL,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libevt_file_free(
	          &file,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "file",
	 file );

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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file != NULL )
	{
		libevt_file_free(
		 &file,
		 NULL );
	}
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the export_handle_posix_time_value_fprint function
 * Returns 1 if successful or 0 if not
 */
int evt_test_tools_export_handle_posix_time_value_fprint(
     void )
{
	FILE *notify_stream            = NULL;
	export_handle_t *export_handle = NULL;
	libcerror_error_t *error       = NULL;
	int result                     = 0;

	/* Test error cases
	 */
	result = export_handle_posix_time_value_fprint(
	          NULL,
	          "Creation time",
	          0,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	notify_stream = tmpfile();

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "notify_stream",
	 notify_stream );

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	export_handle->notify_stream = notify_stream;

	/* Test regular cases (0 and non-zero POSIX time)
	 */
	result = export_handle_posix_time_value_fprint(
	          export_handle,
	          "Creation time",
	          0,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EVT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_posix_time_value_fprint(
	          export_handle,
	          "Creation time",
	          0x4cdb4279UL,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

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

	fclose(
	 notify_stream );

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
	if( notify_stream != NULL )
	{
		fclose(
		 notify_stream );
	}
	return( 0 );
}

/* Tests exporting a synthetic EVT file, records, messages, and value strings
 * Returns 1 if successful or 0 if not
 */
int evt_test_tools_export_handle_export_file_and_messages(
     void )
{
	uint8_t evt_data[ 532 ] = {
		/* File header (48 bytes): first_record=48, eof_record=348 (0x15c), last=3, first=1
		 */
		0x30, 0x00, 0x00, 0x00, 0x4c, 0x66, 0x4c, 0x65, 0x01, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00,
		0x30, 0x00, 0x00, 0x00, 0x5c, 0x01, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00,
		0x14, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x30, 0x00, 0x00, 0x00,
		/* Event record 1 (156 bytes) at offset 48: has User SID, category=1, 2 strings, 4-byte data
		 */
		0x9c, 0x00, 0x00, 0x00, 0x4c, 0x66, 0x4c, 0x65, 0x01, 0x00, 0x00, 0x00, 0x79, 0x42, 0xdb, 0x4c,
		0x79, 0x42, 0xdb, 0x4c, 0xe8, 0x03, 0x00, 0x40, 0x04, 0x00, 0x02, 0x00, 0x01, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x74, 0x00, 0x00, 0x00, 0x0c, 0x00, 0x00, 0x00, 0x68, 0x00, 0x00, 0x00,
		0x04, 0x00, 0x00, 0x00, 0x90, 0x00, 0x00, 0x00, 0x4c, 0x00, 0x6f, 0x00, 0x61, 0x00, 0x64, 0x00,
		0x50, 0x00, 0x65, 0x00, 0x72, 0x00, 0x66, 0x00, 0x00, 0x00, 0x57, 0x00, 0x4b, 0x00, 0x53, 0x00,
		0x2d, 0x00, 0x57, 0x00, 0x49, 0x00, 0x4e, 0x00, 0x58, 0x00, 0x50, 0x00, 0x33, 0x00, 0x32, 0x00,
		0x42, 0x00, 0x49, 0x00, 0x54, 0x00, 0x00, 0x00, 0x01, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x05,
		0x20, 0x00, 0x00, 0x00, 0x52, 0x00, 0x53, 0x00, 0x56, 0x00, 0x50, 0x00, 0x00, 0x00, 0x51, 0x00,
		0x6f, 0x00, 0x53, 0x00, 0x20, 0x00, 0x52, 0x00, 0x53, 0x00, 0x56, 0x00, 0x50, 0x00, 0x00, 0x00,
		0x0c, 0x14, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x9c, 0x00, 0x00, 0x00,
		/* Event record 2 (144 bytes) at offset 204: no User SID, event_type=1
		 */
		0x90, 0x00, 0x00, 0x00, 0x4c, 0x66, 0x4c, 0x65, 0x02, 0x00, 0x00, 0x00, 0x79, 0x42, 0xdb, 0x4c,
		0x79, 0x42, 0xdb, 0x4c, 0xe8, 0x03, 0x00, 0x40, 0x01, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x68, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x68, 0x00, 0x00, 0x00,
		0x04, 0x00, 0x00, 0x00, 0x84, 0x00, 0x00, 0x00, 0x4c, 0x00, 0x6f, 0x00, 0x61, 0x00, 0x64, 0x00,
		0x50, 0x00, 0x65, 0x00, 0x72, 0x00, 0x66, 0x00, 0x00, 0x00, 0x57, 0x00, 0x4b, 0x00, 0x53, 0x00,
		0x2d, 0x00, 0x57, 0x00, 0x49, 0x00, 0x4e, 0x00, 0x58, 0x00, 0x50, 0x00, 0x33, 0x00, 0x32, 0x00,
		0x42, 0x00, 0x49, 0x00, 0x54, 0x00, 0x00, 0x00, 0x52, 0x00, 0x53, 0x00, 0x56, 0x00, 0x50, 0x00,
		0x00, 0x00, 0x51, 0x00, 0x6f, 0x00, 0x53, 0x00, 0x20, 0x00, 0x52, 0x00, 0x53, 0x00, 0x56, 0x00,
		0x50, 0x00, 0x00, 0x00, 0x0c, 0x14, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x90, 0x00, 0x00, 0x00,
		/* End of file record (40 bytes) at offset 348 (0x15c)
		 */
		0x28, 0x00, 0x00, 0x00, 0x11, 0x11, 0x11, 0x11, 0x22, 0x22, 0x22, 0x22, 0x33, 0x33, 0x33, 0x33,
		0x44, 0x44, 0x44, 0x44, 0x30, 0x00, 0x00, 0x00, 0x5c, 0x01, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00,
		0x01, 0x00, 0x00, 0x00, 0x28, 0x00, 0x00, 0x00,
		/* Recoverable event record (144 bytes) at offset 388
		 */
		0x90, 0x00, 0x00, 0x00, 0x4c, 0x66, 0x4c, 0x65, 0x03, 0x00, 0x00, 0x00, 0x79, 0x42, 0xdb, 0x4c,
		0x79, 0x42, 0xdb, 0x4c, 0xe8, 0x03, 0x00, 0x40, 0x02, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x68, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x68, 0x00, 0x00, 0x00,
		0x04, 0x00, 0x00, 0x00, 0x84, 0x00, 0x00, 0x00, 0x4c, 0x00, 0x6f, 0x00, 0x61, 0x00, 0x64, 0x00,
		0x50, 0x00, 0x65, 0x00, 0x72, 0x00, 0x66, 0x00, 0x00, 0x00, 0x57, 0x00, 0x4b, 0x00, 0x53, 0x00,
		0x2d, 0x00, 0x57, 0x00, 0x49, 0x00, 0x4e, 0x00, 0x58, 0x00, 0x50, 0x00, 0x33, 0x00, 0x32, 0x00,
		0x42, 0x00, 0x49, 0x00, 0x54, 0x00, 0x00, 0x00, 0x52, 0x00, 0x53, 0x00, 0x56, 0x00, 0x50, 0x00,
		0x00, 0x00, 0x51, 0x00, 0x6f, 0x00, 0x53, 0x00, 0x20, 0x00, 0x52, 0x00, 0x53, 0x00, 0x56, 0x00,
		0x50, 0x00, 0x00, 0x00, 0x0c, 0x14, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x90, 0x00, 0x00, 0x00 };

	system_character_t format_string[ 96 ];
	system_character_t value_string[ 64 ];

	const system_character_t *temp_filename = _SYSTEM_STRING( "evt_test_export_handle.evt" );
	const system_character_t *log_filename  = _SYSTEM_STRING( "evt_test_export_handle.log" );
	FILE *file_stream                       = NULL;
	FILE *notify_stream                     = NULL;
	export_handle_t *export_handle          = NULL;
	libcerror_error_t *error                = NULL;
	libevt_record_t *record                 = NULL;
	log_handle_t *log_handle                = NULL;
	message_string_t *message_string        = NULL;
	size_t string_index                     = 0;
	system_character_t last_character       = 0;
	int result                              = 0;

	/* Write synthetic EVT file
	 */
	file_stream = fopen(
	               "evt_test_export_handle.evt",
	               "wb" );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	fwrite(
	 evt_data,
	 1,
	 sizeof( evt_data ),
	 file_stream );

	fclose(
	 file_stream );

	file_stream = NULL;

	notify_stream = tmpfile();

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "notify_stream",
	 notify_stream );

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	export_handle->notify_stream = notify_stream;

	result = log_handle_initialize(
	          &log_handle,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = log_handle_open(
	          log_handle,
	          log_filename,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test export_handle_export_file error cases
	 */
	result = export_handle_export_file(
	          NULL,
	          log_handle,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test export_handle_export_records error cases
	 */
	result = export_handle_export_records(
	          NULL,
	          NULL,
	          log_handle,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_handle_export_records(
	          export_handle,
	          NULL,
	          log_handle,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test export_handle_export_record error cases
	 */
	result = export_handle_export_record(
	          NULL,
	          NULL,
	          log_handle,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_handle_export_record(
	          export_handle,
	          NULL,
	          log_handle,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test export_handle_export_record_event_category and event_message error cases
	 */
	result = export_handle_export_record_event_category(
	          NULL,
	          NULL,
	          _SYSTEM_STRING( "LoadPerf" ),
	          8,
	          log_handle,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_handle_export_record_event_message(
	          NULL,
	          NULL,
	          _SYSTEM_STRING( "LoadPerf" ),
	          8,
	          0x400003e8UL,
	          log_handle,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Open input EVT file and export in ALL, ITEMS, and RECOVERED modes
	 */
	result = export_handle_set_event_log_type(
	          export_handle,
	          _SYSTEM_STRING( "system" ),
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_open_input(
	          export_handle,
	          temp_filename,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	export_handle->export_mode = EXPORT_MODE_ITEMS;

	result = export_handle_export_file(
	          export_handle,
	          log_handle,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	export_handle->export_mode = EXPORT_MODE_RECOVERED;

	result = export_handle_export_file(
	          export_handle,
	          log_handle,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	export_handle->export_mode = EXPORT_MODE_ALL;

	result = export_handle_export_file(
	          export_handle,
	          NULL,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Exercise export_handle_print_message_string with all escape sequences
	 */
	if( system_string_copy(
	     format_string,
	     _SYSTEM_STRING( "A%r% %!%.%b%n%tB\r\n\nC%1" ),
	     23 ) == NULL )
	{
		goto on_error;
	}
	string_index   = 0;
	last_character = 0;

	result = export_handle_print_message_string(
	          export_handle,
	          format_string,
	          22,
	          &string_index,
	          &last_character,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Exercise export_handle_print_value_string with %%, %0, and parameter overflow
	 */
	if( system_string_copy(
	     value_string,
	     _SYSTEM_STRING( "V%%x %%12%0tail" ),
	     16 ) == NULL )
	{
		goto on_error;
	}
	last_character = 0;

	result = export_handle_print_value_string(
	          export_handle,
	          _SYSTEM_STRING( "no-such.dll" ),
	          11,
	          value_string,
	          15,
	          &last_character,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_print_value_string(
	          export_handle,
	          NULL,
	          0,
	          value_string,
	          15,
	          &last_character,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	if( system_string_copy(
	     value_string,
	     _SYSTEM_STRING( "%%99999999999" ),
	     14 ) == NULL )
	{
		goto on_error;
	}
	result = export_handle_print_value_string(
	          export_handle,
	          NULL,
	          0,
	          value_string,
	          13,
	          &last_character,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Exercise export_handle_print_message with a real record and format specifiers
	 */
	result = libevt_file_get_record_by_index(
	          export_handle->input_file,
	          0,
	          &record,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = message_string_initialize(
	          &message_string,
	          1,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	message_string->string_size = 35;
	message_string->string      = system_string_allocate(
	                               message_string->string_size );

	EVT_TEST_ASSERT_IS_NOT_NULL(
	 "message_string->string",
	 message_string->string );

	if( system_string_copy(
	     message_string->string,
	     _SYSTEM_STRING( "M %% %1 %2!s! %12 %r%b%n%t\r\n\n%0end" ),
	     35 ) == NULL )
	{
		goto on_error;
	}
	result = export_handle_print_message(
	          export_handle,
	          NULL,
	          0,
	          message_string,
	          record,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test unsupported conversion specifier (%z)
	 */
	if( system_string_copy(
	     message_string->string,
	     _SYSTEM_STRING( "Bad %z" ),
	     7 ) == NULL )
	{
		goto on_error;
	}
	message_string->string_size = 7;

	result = export_handle_print_message(
	          export_handle,
	          NULL,
	          0,
	          message_string,
	          record,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test unsupported format specifier (!d!)
	 */
	if( system_string_copy(
	     message_string->string,
	     _SYSTEM_STRING( "Bad %1!d!x" ),
	     11 ) == NULL )
	{
		goto on_error;
	}
	message_string->string_size = 11;

	result = export_handle_print_message(
	          export_handle,
	          NULL,
	          0,
	          message_string,
	          record,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = message_string_free(
	          &message_string,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libevt_record_free(
	          &record,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_close_input(
	          export_handle,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = log_handle_close(
	          log_handle,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = log_handle_free(
	          &log_handle,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_free(
	          &export_handle,
	          &error );

	EVT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	fclose(
	 notify_stream );

	notify_stream = NULL;

	remove(
	 "evt_test_export_handle.evt" );
	remove(
	 "evt_test_export_handle.log" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( message_string != NULL )
	{
		message_string_free(
		 &message_string,
		 NULL );
	}
	if( record != NULL )
	{
		libevt_record_free(
		 &record,
		 NULL );
	}
	if( log_handle != NULL )
	{
		log_handle_free(
		 &log_handle,
		 NULL );
	}
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	if( file_stream != NULL )
	{
		fclose(
		 file_stream );
	}
	if( notify_stream != NULL )
	{
		fclose(
		 notify_stream );
	}
	remove(
	 "evt_test_export_handle.evt" );
	remove(
	 "evt_test_export_handle.log" );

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

	EVT_TEST_RUN(
	 "export_handle_print_message",
	 evt_test_tools_export_handle_print_message );

	EVT_TEST_RUN(
	 "export_handle_print_message_string",
	 evt_test_tools_export_handle_print_message_string );

	EVT_TEST_RUN(
	 "export_handle_print_value_string",
	 evt_test_tools_export_handle_print_value_string );

	EVT_TEST_RUN(
	 "export_handle_export_recovered_records",
	 evt_test_tools_export_handle_export_recovered_records );

	EVT_TEST_RUN(
	 "export_handle_posix_time_value_fprint",
	 evt_test_tools_export_handle_posix_time_value_fprint );

	EVT_TEST_RUN(
	 "export_handle_export_file_and_messages",
	 evt_test_tools_export_handle_export_file_and_messages );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
