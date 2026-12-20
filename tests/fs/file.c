TEST(ZZ) {
	String path = String_INIT("tests/fs/file.txt");

	FsFile file;

	FsRes_ASSERT(FsFile_open(path, FsFileMode_Read, &file));

	usize size;
	FsRes_ASSERT(FsFile_size(&file, &size));

	PRINTA(ctx->log, "opened file ",path," with size ",size,"\n");

	FsMapping mapping;
	FsRes_ASSERT(FsFile_map(&file, FsMappingMode_Read, &mapping));

	PRINTA(ctx->log, String_create(FsMapping_data(&mapping), FsMapping_size(&mapping)));

	return 0;
}
