#ifndef NtConsoleSink_CONVBUFSIZE
	#define NtConsoleSink_CONVBUFSIZE 128
#endif

SinkRes nt_writeconsole(HANDLE console, ConstPtr src, usize src_size) {
	const u8 *src_it = src;

	u16 buf[NtConsoleSink_CONVBUFSIZE];
	constexpr auto buf_size = _Countof(buf);

	while (true) {
		auto const conv_res = utf8_conv_utf16le(src_it, src_size, buf, buf_size);
		if (UtfRes_get(conv_res.res))
			return SinkRes_ErrConv;

		if (conv_res.out == 0) break;

		src_it += conv_res.in;
		src_size -= (usize)conv_res.in;

		auto const write_res = WriteConsoleW(console, buf, (DWORD)conv_res.out, nullptr, nullptr);
		if (!write_res)
			return SinkRes_ErrUnknown;
	}

	return SinkRes_Ok;
}

SinkRes NtConsoleSink_invoke(i32 hnd, SinkReq req, Ptr aux, ConstPtr src) {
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


	usize const req_size = FIELD_GET(SinkSize, req);

	auto const res = nt_writeconsole((HANDLE)(iword)hnd, src, req_size);
	if (res) return res;

	if (aux) *(usize*)aux = req_size;

	return SinkRes_Ok;
}

ISink_GENERATE_KNOWN(NtConsoleSink, i32)
