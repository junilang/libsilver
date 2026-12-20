SinkRes NtFileSink_invoke(i32 hnd, SinkReq req, Ptr aux, ConstPtr src) {
	constexpr SinkAttr attr = FLAGS(SinkAttr,
		IntentWrite, IntentFlush, Concurrent
	);

	switch (FIELD_GET_CAST(SinkIntent, req)) {
		default:
			return SinkRes_ErrUnsupported;

		case SinkIntent_Push:
		case SinkIntent_Flush:
			return SinkRes_Ok;

		case SinkIntent_Attr:
			*(SinkAttr*)aux = attr;
			return SinkRes_Ok;

		case SinkIntent_Write:
	}

	DWORD write_size;
	usize const req_size = FIELD_GET(SinkSize, req);

	// TODO add overflow check converting from usize to DWORD

	auto const res = WriteFile(
		(HANDLE)(iword)hnd, src, (DWORD)req_size,
		&write_size, nullptr
	);
	if (!res) {
		return SinkRes_ErrUnknown;
	}

	//auto const write_size = (usize)res;
	if (aux) *(usize*)aux = (usize)write_size;

	/*
	if (write_size < req_size) {
		if (req & FLAG(SinkFlag_Partial))
			return SinkRes_Partial;
		return SinkRes_ErrOverflow;
	}
	*/

	return SinkRes_Ok;
}

ISink_GENERATE_KNOWN(NtFileSink, i32)
