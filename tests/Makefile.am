AUTOMAKE_OPTIONS = subdir-objects

AM_CPPFLAGS = \
	-I../include -I$(top_srcdir)/include \
	-I../common -I$(top_srcdir)/common \
	@LIBCERROR_CPPFLAGS@ \
	@LIBCTHREADS_CPPFLAGS@ \
	@LIBCDATA_CPPFLAGS@ \
	@LIBCLOCALE_CPPFLAGS@ \
	@LIBCNOTIFY_CPPFLAGS@ \
	@LIBCSPLIT_CPPFLAGS@ \
	@LIBUNA_CPPFLAGS@ \
	@LIBCFILE_CPPFLAGS@ \
	@LIBCPATH_CPPFLAGS@ \
	@LIBBFIO_CPPFLAGS@ \
	@LIBFCACHE_CPPFLAGS@ \
	@LIBFDATA_CPPFLAGS@ \
	@LIBFGUID_CPPFLAGS@ \
	@LIBFVALUE_CPPFLAGS@ \
	@LIBFPLIST_CPPFLAGS@ \
	@ZLIB_CPPFLAGS@ \
	@LIBCRYPTO_CPPFLAGS@ \
	@LIBHMAC_CPPFLAGS@ \
	@LIBCAES_CPPFLAGS@ \
	@PTHREAD_CPPFLAGS@ \
	@LIBFVDE_DLL_IMPORT@

BUILT_SOURCES = package.m4

check_AUTOTESTS = \
	test_library \
	test_manpages \
	test_tools

if HAVE_PYTHON_TESTS
check_AUTOTESTS += test_python_module
endif

check_SCRIPTS = \
	pyfvde_test_logical_volume.py \
	pyfvde_test_physical_volume.py \
	pyfvde_test_support.py \
	pyfvde_test_volume.py \
	pyfvde_test_volume_group.py

check_PROGRAMS = \
	fvde_test_bit_stream \
	fvde_test_checksum \
	fvde_test_compression \
	fvde_test_deflate \
	fvde_test_encrypted_metadata \
	fvde_test_encryption_context \
	fvde_test_encryption_context_plist \
	fvde_test_error \
	fvde_test_huffman_tree \
	fvde_test_io_handle \
	fvde_test_keyring \
	fvde_test_logical_volume \
	fvde_test_logical_volume_descriptor \
	fvde_test_metadata \
	fvde_test_metadata_block \
	fvde_test_notify \
	fvde_test_password \
	fvde_test_physical_volume \
	fvde_test_physical_volume_descriptor \
	fvde_test_sector_data \
	fvde_test_segment_descriptor \
	fvde_test_support \
	fvde_test_tools_byte_size_string \
	fvde_test_tools_getopt \
	fvde_test_tools_info_handle \
	fvde_test_tools_input \
	fvde_test_tools_mount_file_entry \
	fvde_test_tools_mount_file_system \
	fvde_test_tools_mount_handle \
	fvde_test_tools_output \
	fvde_test_tools_signal \
	fvde_test_tools_wipekey_handle \
	fvde_test_volume \
	fvde_test_volume_data_handle \
	fvde_test_volume_group \
	fvde_test_volume_header

fvde_test_bit_stream_SOURCES = \
	fvde_test_bit_stream.c \
	fvde_test_libcerror.h \
	fvde_test_libfvde.h \
	fvde_test_macros.h \
	fvde_test_memory.c fvde_test_memory.h \
	fvde_test_unused.h

fvde_test_bit_stream_LDADD = \
	../libfvde/libfvde.la \
	@LIBCERROR_LIBADD@

fvde_test_checksum_SOURCES = \
	fvde_test_checksum.c \
	fvde_test_libcerror.h \
	fvde_test_libfvde.h \
	fvde_test_macros.h \
	fvde_test_unused.h

fvde_test_checksum_LDADD = \
	../libfvde/libfvde.la \
	@LIBCERROR_LIBADD@

fvde_test_compression_SOURCES = \
	fvde_test_compression.c \
	fvde_test_libcerror.h \
	fvde_test_libfvde.h \
	fvde_test_macros.h \
	fvde_test_memory.c fvde_test_memory.h \
	fvde_test_unused.h

fvde_test_compression_LDADD = \
	../libfvde/libfvde.la \
	@LIBCERROR_LIBADD@

fvde_test_deflate_SOURCES = \
	fvde_test_deflate.c \
	fvde_test_libcerror.h \
	fvde_test_libcnotify.h \
	fvde_test_libfvde.h \
	fvde_test_macros.h \
	fvde_test_unused.h

fvde_test_deflate_LDADD = \
	@LIBCNOTIFY_LIBADD@ \
	../libfvde/libfvde.la \
	@LIBCERROR_LIBADD@

fvde_test_encrypted_metadata_SOURCES = \
	fvde_test_encrypted_metadata.c \
	fvde_test_libbfio.h \
	fvde_test_libcaes.h \
	fvde_test_libcdata.h \
	fvde_test_libcerror.h \
	fvde_test_libfvde.h \
	fvde_test_macros.h \
	fvde_test_memory.c fvde_test_memory.h \
	fvde_test_unused.h

fvde_test_encrypted_metadata_LDADD = \
	@LIBBFIO_LIBADD@ \
	@LIBCAES_LIBADD@ \
	@LIBCRYPTO_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libfvde/libfvde.la \
	@LIBCERROR_LIBADD@

fvde_test_encryption_context_SOURCES = \
	fvde_test_encryption_context.c \
	fvde_test_libcerror.h \
	fvde_test_libfvde.h \
	fvde_test_macros.h \
	fvde_test_memory.c fvde_test_memory.h \
	fvde_test_unused.h

fvde_test_encryption_context_LDADD = \
	../libfvde/libfvde.la \
	@LIBCERROR_LIBADD@

fvde_test_encryption_context_plist_SOURCES = \
	fvde_test_encryption_context_plist.c \
	fvde_test_libbfio.h \
	fvde_test_libcaes.h \
	fvde_test_libcerror.h \
	fvde_test_libfplist.h \
	fvde_test_libfvde.h \
	fvde_test_macros.h \
	fvde_test_memory.c fvde_test_memory.h \
	fvde_test_unused.h

fvde_test_encryption_context_plist_LDADD = \
	@LIBBFIO_LIBADD@ \
	@LIBCAES_LIBADD@ \
	@LIBCRYPTO_LIBADD@ \
	@LIBFPLIST_LIBADD@ \
	@LIBFVALUE_LIBADD@ \
	@LIBFGUID_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libfvde/libfvde.la \
	@LIBCERROR_LIBADD@

fvde_test_error_SOURCES = \
	fvde_test_error.c \
	fvde_test_libfvde.h \
	fvde_test_macros.h \
	fvde_test_unused.h

fvde_test_error_LDADD = \
	../libfvde/libfvde.la

fvde_test_huffman_tree_SOURCES = \
	fvde_test_huffman_tree.c \
	fvde_test_libcerror.h \
	fvde_test_libfvde.h \
	fvde_test_macros.h \
	fvde_test_memory.c fvde_test_memory.h \
	fvde_test_unused.h

fvde_test_huffman_tree_LDADD = \
	../libfvde/libfvde.la \
	@LIBCERROR_LIBADD@

fvde_test_io_handle_SOURCES = \
	fvde_test_io_handle.c \
	fvde_test_libcerror.h \
	fvde_test_libfvde.h \
	fvde_test_macros.h \
	fvde_test_memory.c fvde_test_memory.h \
	fvde_test_unused.h

fvde_test_io_handle_LDADD = \
	../libfvde/libfvde.la \
	@LIBCERROR_LIBADD@

fvde_test_keyring_SOURCES = \
	fvde_test_keyring.c \
	fvde_test_libcerror.h \
	fvde_test_libfvde.h \
	fvde_test_macros.h \
	fvde_test_memory.c fvde_test_memory.h \
	fvde_test_unused.h

fvde_test_keyring_LDADD = \
	../libfvde/libfvde.la \
	@LIBCERROR_LIBADD@

fvde_test_logical_volume_SOURCES = \
	fvde_test_libbfio.h \
	fvde_test_libcdata.h \
	fvde_test_libcerror.h \
	fvde_test_libfvde.h \
	fvde_test_logical_volume.c \
	fvde_test_macros.h \
	fvde_test_memory.c fvde_test_memory.h \
	fvde_test_unused.h

fvde_test_logical_volume_LDADD = \
	@LIBBFIO_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libfvde/libfvde.la \
	@LIBCERROR_LIBADD@

fvde_test_logical_volume_descriptor_SOURCES = \
	fvde_test_libcdata.h \
	fvde_test_libcerror.h \
	fvde_test_libfvde.h \
	fvde_test_logical_volume_descriptor.c \
	fvde_test_macros.h \
	fvde_test_memory.c fvde_test_memory.h \
	fvde_test_unused.h

fvde_test_logical_volume_descriptor_LDADD = \
	@LIBCDATA_LIBADD@ \
	../libfvde/libfvde.la \
	@LIBCERROR_LIBADD@

fvde_test_metadata_SOURCES = \
	fvde_test_libbfio.h \
	fvde_test_libcerror.h \
	fvde_test_libfvde.h \
	fvde_test_macros.h \
	fvde_test_memory.c fvde_test_memory.h \
	fvde_test_metadata.c \
	fvde_test_unused.h

fvde_test_metadata_LDADD = \
	@LIBBFIO_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libfvde/libfvde.la \
	@LIBCERROR_LIBADD@

fvde_test_metadata_block_SOURCES = \
	fvde_test_libcerror.h \
	fvde_test_libfvde.h \
	fvde_test_macros.h \
	fvde_test_memory.c fvde_test_memory.h \
	fvde_test_metadata_block.c \
	fvde_test_unused.h

fvde_test_metadata_block_LDADD = \
	../libfvde/libfvde.la \
	@LIBCERROR_LIBADD@

fvde_test_notify_SOURCES = \
	fvde_test_function_hooks.c fvde_test_function_hooks.h \
	fvde_test_libcerror.h \
	fvde_test_libfvde.h \
	fvde_test_macros.h \
	fvde_test_notify.c \
	fvde_test_unused.h

fvde_test_notify_LDADD = \
	../libfvde/libfvde.la \
	@LIBCERROR_LIBADD@

fvde_test_password_SOURCES = \
	fvde_test_libcerror.h \
	fvde_test_libfvde.h \
	fvde_test_macros.h \
	fvde_test_memory.c fvde_test_memory.h \
	fvde_test_password.c \
	fvde_test_unused.h

fvde_test_password_LDADD = \
	../libfvde/libfvde.la \
	@LIBCERROR_LIBADD@

fvde_test_physical_volume_SOURCES = \
	fvde_test_libcerror.h \
	fvde_test_libfvde.h \
	fvde_test_physical_volume.c \
	fvde_test_macros.h \
	fvde_test_memory.c fvde_test_memory.h \
	fvde_test_unused.h

fvde_test_physical_volume_LDADD = \
	../libfvde/libfvde.la \
	@LIBCERROR_LIBADD@

fvde_test_physical_volume_descriptor_SOURCES = \
	fvde_test_libcerror.h \
	fvde_test_libfvde.h \
	fvde_test_macros.h \
	fvde_test_memory.c fvde_test_memory.h \
	fvde_test_physical_volume_descriptor.c \
	fvde_test_unused.h

fvde_test_physical_volume_descriptor_LDADD = \
	../libfvde/libfvde.la \
	@LIBCERROR_LIBADD@

fvde_test_sector_data_SOURCES = \
	fvde_test_libbfio.h \
	fvde_test_libcerror.h \
	fvde_test_libfvde.h \
	fvde_test_macros.h \
	fvde_test_memory.c fvde_test_memory.h \
	fvde_test_sector_data.c \
	fvde_test_unused.h

fvde_test_sector_data_LDADD = \
	@LIBBFIO_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libfvde/libfvde.la \
	@LIBCERROR_LIBADD@

fvde_test_segment_descriptor_SOURCES = \
	fvde_test_libcdata.h \
	fvde_test_libcerror.h \
	fvde_test_libfvde.h \
	fvde_test_macros.h \
	fvde_test_memory.c fvde_test_memory.h \
	fvde_test_segment_descriptor.c \
	fvde_test_unused.h

fvde_test_segment_descriptor_LDADD = \
	@LIBCDATA_LIBADD@ \
	../libfvde/libfvde.la \
	@LIBCERROR_LIBADD@

fvde_test_support_SOURCES = \
	fvde_test_functions.c fvde_test_functions.h \
	fvde_test_getopt.c fvde_test_getopt.h \
	fvde_test_libbfio.h \
	fvde_test_libcerror.h \
	fvde_test_libclocale.h \
	fvde_test_libcnotify.h \
	fvde_test_libfvde.h \
	fvde_test_libuna.h \
	fvde_test_macros.h \
	fvde_test_memory.c fvde_test_memory.h \
	fvde_test_support.c \
	fvde_test_unused.h

fvde_test_support_LDADD = \
	@LIBBFIO_LIBADD@ \
	@LIBCPATH_LIBADD@ \
	@LIBCFILE_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCSPLIT_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libfvde/libfvde.la \
	@LIBCERROR_LIBADD@

fvde_test_tools_byte_size_string_SOURCES = \
	../fvdetools/byte_size_string.c ../fvdetools/byte_size_string.h \
	fvde_test_libcerror.h \
	fvde_test_macros.h \
	fvde_test_tools_byte_size_string.c \
	fvde_test_unused.h

fvde_test_tools_byte_size_string_LDADD = \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCERROR_LIBADD@

fvde_test_tools_getopt_SOURCES = \
	../fvdetools/fvdetools_getopt.c ../fvdetools/fvdetools_getopt.h \
	fvde_test_libcerror.h \
	fvde_test_macros.h \
	fvde_test_tools_getopt.c \
	fvde_test_unused.h

fvde_test_tools_getopt_LDADD = \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCERROR_LIBADD@

fvde_test_tools_info_handle_SOURCES = \
	../fvdetools/byte_size_string.c ../fvdetools/byte_size_string.h \
	../fvdetools/fvdetools_input.c ../fvdetools/fvdetools_input.h \
	../fvdetools/info_handle.c ../fvdetools/info_handle.h \
	fvde_test_getopt.c fvde_test_getopt.h \
	fvde_test_libcerror.h \
	fvde_test_libfvde.h \
	fvde_test_macros.h \
	fvde_test_memory.c fvde_test_memory.h \
	fvde_test_tools_info_handle.c \
	fvde_test_unused.h

fvde_test_tools_info_handle_LDADD = \
	@LIBFGUID_LIBADD@ \
	@LIBBFIO_LIBADD@ \
	@LIBCPATH_LIBADD@ \
	@LIBCFILE_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCSPLIT_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libfvde/libfvde.la \
	@LIBCERROR_LIBADD@

fvde_test_tools_input_SOURCES = \
	../fvdetools/fvdetools_input.c ../fvdetools/fvdetools_input.h \
	fvde_test_libcerror.h \
	fvde_test_macros.h \
	fvde_test_tools_input.c \
	fvde_test_unused.h

fvde_test_tools_input_LDADD = \
	@LIBCERROR_LIBADD@

fvde_test_tools_mount_file_entry_SOURCES = \
	../fvdetools/fvdetools_input.c ../fvdetools/fvdetools_input.h \
	../fvdetools/mount_file_entry.c ../fvdetools/mount_file_entry.h \
	../fvdetools/mount_file_system.c ../fvdetools/mount_file_system.h \
	../fvdetools/mount_handle.c ../fvdetools/mount_handle.h \
	fvde_test_getopt.c fvde_test_getopt.h \
	fvde_test_libcerror.h \
	fvde_test_libfvde.h \
	fvde_test_macros.h \
	fvde_test_memory.c fvde_test_memory.h \
	fvde_test_tools_mount_file_entry.c \
	fvde_test_unused.h

fvde_test_tools_mount_file_entry_LDADD = \
	@LIBBFIO_LIBADD@ \
	@LIBCPATH_LIBADD@ \
	@LIBCFILE_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCSPLIT_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libfvde/libfvde.la \
	@LIBCERROR_LIBADD@

fvde_test_tools_mount_file_system_SOURCES = \
	../fvdetools/mount_file_system.c ../fvdetools/mount_file_system.h \
	fvde_test_libcerror.h \
	fvde_test_libfvde.h \
	fvde_test_macros.h \
	fvde_test_memory.c fvde_test_memory.h \
	fvde_test_tools_mount_file_system.c \
	fvde_test_unused.h

fvde_test_tools_mount_file_system_LDADD = \
	@LIBCDATA_LIBADD@ \
	../libfvde/libfvde.la \
	@LIBCERROR_LIBADD@

fvde_test_tools_mount_handle_SOURCES = \
	../fvdetools/fvdetools_input.c ../fvdetools/fvdetools_input.h \
	../fvdetools/mount_file_entry.c ../fvdetools/mount_file_entry.h \
	../fvdetools/mount_file_system.c ../fvdetools/mount_file_system.h \
	../fvdetools/mount_handle.c ../fvdetools/mount_handle.h \
	fvde_test_getopt.c fvde_test_getopt.h \
	fvde_test_libcerror.h \
	fvde_test_libfvde.h \
	fvde_test_macros.h \
	fvde_test_memory.c fvde_test_memory.h \
	fvde_test_tools_mount_handle.c \
	fvde_test_unused.h

fvde_test_tools_mount_handle_LDADD = \
	@LIBBFIO_LIBADD@ \
	@LIBCPATH_LIBADD@ \
	@LIBCFILE_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCSPLIT_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libfvde/libfvde.la \
	@LIBCERROR_LIBADD@

fvde_test_tools_output_SOURCES = \
	../fvdetools/fvdetools_output.c ../fvdetools/fvdetools_output.h \
	fvde_test_libcerror.h \
	fvde_test_macros.h \
	fvde_test_tools_output.c \
	fvde_test_unused.h

fvde_test_tools_output_LDADD = \
	../libfvde/libfvde.la \
	@LIBCERROR_LIBADD@ \
	@LIBINTL@

fvde_test_tools_signal_SOURCES = \
	../fvdetools/fvdetools_signal.c ../fvdetools/fvdetools_signal.h \
	fvde_test_function_hooks.c fvde_test_function_hooks.h \
	fvde_test_libcerror.h \
	fvde_test_macros.h \
	fvde_test_tools_signal.c \
	fvde_test_unused.h

fvde_test_tools_signal_LDADD = \
	../libfvde/libfvde.la \
	@LIBCERROR_LIBADD@

fvde_test_tools_wipekey_handle_SOURCES = \
	../fvdetools/wipekey_handle.c ../fvdetools/wipekey_handle.h \
	fvde_test_libcaes.h \
	fvde_test_libcerror.h \
	fvde_test_macros.h \
	fvde_test_memory.c fvde_test_memory.h \
	fvde_test_tools_wipekey_handle.c \
	fvde_test_unused.h

fvde_test_tools_wipekey_handle_LDADD = \
	@LIBCAES_LIBADD@ \
	@LIBCRYPTO_LIBADD@ \
	@LIBBFIO_LIBADD@ \
	@LIBCPATH_LIBADD@ \
	@LIBCFILE_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCSPLIT_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libfvde/libfvde.la \
	@LIBCERROR_LIBADD@

fvde_test_volume_SOURCES = \
	fvde_test_functions.c fvde_test_functions.h \
	fvde_test_getopt.c fvde_test_getopt.h \
	fvde_test_libbfio.h \
	fvde_test_libcaes.h \
	fvde_test_libcerror.h \
	fvde_test_libclocale.h \
	fvde_test_libcnotify.h \
	fvde_test_libfvde.h \
	fvde_test_libuna.h \
	fvde_test_macros.h \
	fvde_test_memory.c fvde_test_memory.h \
	fvde_test_unused.h \
	fvde_test_volume.c

fvde_test_volume_LDADD = \
	@LIBBFIO_LIBADD@ \
	@LIBCAES_LIBADD@ \
	@LIBCRYPTO_LIBADD@ \
	@LIBCPATH_LIBADD@ \
	@LIBCFILE_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCSPLIT_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libfvde/libfvde.la \
	@LIBCTHREADS_LIBADD@ \
	@LIBCERROR_LIBADD@ \
	@PTHREAD_LIBADD@

fvde_test_volume_data_handle_SOURCES = \
	fvde_test_libbfio.h \
	fvde_test_libcerror.h \
	fvde_test_libfvde.h \
	fvde_test_macros.h \
	fvde_test_memory.c fvde_test_memory.h \
	fvde_test_unused.h \
	fvde_test_volume_data_handle.c

fvde_test_volume_data_handle_LDADD = \
	@LIBFDATA_LIBADD@ \
	@LIBFCACHE_LIBADD@ \
	@LIBBFIO_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libfvde/libfvde.la \
	@LIBCERROR_LIBADD@

fvde_test_volume_group_SOURCES = \
	fvde_test_libbfio.h \
	fvde_test_libcdata.h \
	fvde_test_libcerror.h \
	fvde_test_libfvde.h \
	fvde_test_macros.h \
	fvde_test_memory.c fvde_test_memory.h \
	fvde_test_unused.h \
	fvde_test_volume_group.c

fvde_test_volume_group_LDADD = \
	@LIBBFIO_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libfvde/libfvde.la \
	@LIBCERROR_LIBADD@

fvde_test_volume_header_SOURCES = \
	fvde_test_functions.c fvde_test_functions.h \
	fvde_test_libbfio.h \
	fvde_test_libcerror.h \
	fvde_test_libfvde.h \
	fvde_test_macros.h \
	fvde_test_memory.c fvde_test_memory.h \
	fvde_test_unused.h \
	fvde_test_volume_header.c

fvde_test_volume_header_LDADD = \
	@LIBBFIO_LIBADD@ \
	@LIBCPATH_LIBADD@ \
	@LIBCFILE_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCSPLIT_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libfvde/libfvde.la \
	@LIBCERROR_LIBADD@

AUTOM4TE = autom4te
AUTOTEST = $(AUTOM4TE) --language=autotest

SUFFIXES = .at

.at:
	$(AM_V_GEN)rm -f $@ $@.tmp; \
	$(AUTOTEST) -I '$(srcdir)' -o $@.tmp $< && \
	mv $@.tmp $@

atconfig: $(top_builddir)/config.status
	cd $(top_builddir) && $(SHELL) ./config.status tests/$@

check-build: $(check_PROGRAMS)

check-local: $(check_AUTOTESTS)
	@find $(top_builddir) -type f -name '*.gcda' -exec rm -f {} +
	@fail=0; \
	for test_suite in $(check_AUTOTESTS); do \
		$(AM_TESTS_ENVIRONMENT) $(SHELL) "./$$test_suite" $(TESTSUITEFLAGS) || fail=1; \
		echo ""; \
	done; \
	exit $$fail

clean-local:
	for test_suite in $(check_AUTOTESTS); do \
		test ! -f "$$test_suite" || $(SHELL) "./$$test_suite" --clean; \
	done

package.m4: $(top_srcdir)/configure.ac
	$(AM_V_GEN):; \
	{ \
	  echo 'm4_define([AT_PACKAGE_NAME], [$(PACKAGE_NAME)])' ; \
	  echo 'm4_define([AT_PACKAGE_TARNAME], [$(PACKAGE_TARNAME)])' ; \
	  echo 'm4_define([AT_PACKAGE_VERSION], [$(PACKAGE_VERSION)])' ; \
	  echo 'm4_define([AT_PACKAGE_STRING], [$(PACKAGE_STRING)])' ; \
	  echo 'm4_define([AT_PACKAGE_BUGREPORT], [$(PACKAGE_BUGREPORT)])' ; \
	} > $@

test_inputs_libfvde.at: generate_test_inputs.sh
	$(SHELL) $(srcdir)/generate_test_inputs.sh $(PACKAGE_NAME) libfvde

test_inputs_pyfvde.at: generate_test_inputs.sh
	$(SHELL) $(srcdir)/generate_test_inputs.sh $(PACKAGE_NAME) pyfvde

test_inputs_fvdeinfo.at: generate_test_inputs.sh
	$(SHELL) $(srcdir)/generate_test_inputs.sh $(PACKAGE_NAME) fvdeinfo

test_library: \
	package.m4 \
	test_inputs_libfvde.at \
	test_library.at \
	test_macros.at

test_manpages: \
	package.m4 \
	test_manpages.at

test_python_module: \
	package.m4 \
	test_inputs_pyfvde.at \
	test_macros.at \
	test_python_module.at

test_tools: \
	package.m4 \
	test_inputs_fvdeinfo.at \
	test_macros.at \
	test_tools.at

EXTRA_DIST = \
	$(check_SCRIPTS) \
	generate_test_inputs.sh \
	package.m4 \
	test_library.at \
	test_macros.at \
	test_manpages.at \
	test_python_module.at \
	test_tools.at

CLEANFILES = \
	$(check_AUTOTESTS) \
	*.exe \
	*.tmp \
	fvde_test_tools_*.log \
	fvde_test_tools_*.plist \
	notify_stream.log \
	test_inputs_*.at

DISTCLEANFILES = \
	*.log \
	atconfig \
	Makefile \
	Makefile.in

