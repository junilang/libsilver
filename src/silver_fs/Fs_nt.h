struct FsFile {
	HANDLE hnd;
};

constexpr usize Fs_maxpath = MAX_PATH;

FsRes FsFile_open(String path, FsFileMode mode, FsFile *out_file) {
	#if Fs_SAFE
		if (String_isnull(path))
			return FsRes_ErrInvalidPath;
	#endif

	u16 path_str[Fs_maxpath + 1];
	auto const conv_res = utf8_conv_utf16le(
		path.data, path.size, path_str, Fs_maxpath
	);

	if (UtfRes_get(conv_res.res)) return FsRes_ErrConv;
	if ((usize)conv_res.in != path.size) return FsRes_ErrPathOverflow;

	path_str[conv_res.out] = 0;

	auto const hnd = CreateFile2(
		path_str,
		GENERIC_READ,
		FILE_SHARE_READ,
		OPEN_EXISTING,
		nullptr
	);

	if (hnd == INVALID_HANDLE_VALUE) {
		// TODO
		return FsRes_ErrUnknown;
	}

	out_file->hnd = hnd;
	return FsRes_Ok;
}

FsRes FsFile_close(FsFile *this) {
	auto const res = CloseHandle(this->hnd);
	if (!res) {
		// TODO
		return FsRes_ErrUnknown;
	}

	this->hnd = INVALID_HANDLE_VALUE;
	return FsRes_Ok;
}

FsRes FsFile_size(const FsFile *this, usize *out_size) {
	LARGE_INTEGER size;
	auto const res = GetFileSizeEx(this->hnd, &size);
	if (!res) {
		// TODO
		return FsRes_ErrUnknown;
	}

	*out_size = (usize)size.QuadPart;
	return FsRes_Ok;
}

struct FsMapping {
	usize size;
	ConstPtr data;
	HANDLE mapping;
};

FsRes FsFile_map(FsFile *this, FsMappingMode mode, FsMapping *out_mapping) {
	switch (mode) {
		default:
			return FsRes_ErrInvalidMappingMode;
		case FsMappingMode_Read:;
	}

	usize size; {
		auto const res = FsFile_size(this, &size);
		if (res) return res;
	}

	auto const mapping = CreateFileMapping2(
		this->hnd, nullptr, SECTION_MAP_READ,
		PAGE_READONLY, 0, 0, nullptr, nullptr, 0
	);

	if (mapping == INVALID_HANDLE_VALUE) {
		// TODO
		return FsRes_ErrUnknown;
	}

	auto const phnd = GetCurrentProcess();

	ConstPtr data = MapViewOfFile3(
		mapping, phnd, nullptr,
		0, 0, 0, PAGE_READONLY,
		nullptr, 0
	);

	if (!data) {
		// TODO cleanup mapping
		return FsRes_ErrUnknown;
	}

	out_mapping->mapping = mapping;
	out_mapping->data = data;
	out_mapping->size = size;

	return FsRes_Ok;
}

FsRes FsMapping_unmap(FsMapping *this) {
	auto const phnd = GetCurrentProcess();

	auto res = UnmapViewOfFile2(phnd, (Ptr)this->data, 0);
	if (!res) {
		// TODO
		return FsRes_ErrUnknown;
	}

	res = CloseHandle(this->mapping);
	if (!res) {
		// TODO
		return FsRes_ErrUnknown;
	}

	this->data = nullptr;
	this->mapping = INVALID_HANDLE_VALUE;
	this->size = 0;

	return FsRes_Ok;
}

usize FsMapping_size(const FsMapping *this) {
	return this->size;
}

ConstPtr FsMapping_data(const FsMapping *this) {
	return this->data;
}
