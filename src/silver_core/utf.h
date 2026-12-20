ENUM_GENERATE(UtfRes, u8,
	Ok, ErrInvalid, ErrIncomplete, ErrUnknown, Aux
)

i32 UtfRes_set(UtfRes res) {
	return -res;
}

UtfRes UtfRes_get(i32 res) {
	if (res < 0)
		return (u8)(-res);

	return 0;
}

i32 utf8_read(const u8 *string, usize string_size, u32 *out_code) {
	if (string_size == 0)
		return 0;

	auto const b0 = string[0];

	// first bit is 0 - regular ascii character
	if ((b0 & 0b1000'0000) == 0b0000'0000) {
		*out_code = (u32)b0;
		return 1;
	}

	i32 result;
	u32 code;

	// 2 byte sequence
	if ((b0 & 0b1110'0000) == 0b1100'0000) {
		// incomplete character
		if (string_size < 2)
			return UtfRes_set(UtfRes_ErrIncomplete);

		auto const b1 = string[1];

		// invalid continuation byte
		if ((b1 & 0b1100'0000) != 0b1000'0000)
			return UtfRes_set(UtfRes_ErrInvalid);

		code = (u32)(
			((b0 & 0b0001'1111) << 6) |
			(b1 & 0b0011'1111)
		);

		result = 2;
	}

	// 3 byte sequence
	else if ((b0 & 0b1111'0000) == 0b1110'0000) {
		// incomplete character
		if (string_size < 3)
			return UtfRes_set(UtfRes_ErrIncomplete);

		auto const b1 = string[1];
		auto const b2 = string[2];

		// invalid continuation bytes
		if (
			((b1 & 0b1100'0000) != 0b1000'0000) ||
			((b2 & 0b1100'0000) != 0b1000'0000)
		)
			return UtfRes_set(UtfRes_ErrInvalid);

		code = (u32)(
			((b0 & 0b0000'1111) << 12) |
			((b1 & 0b0011'1111) << 6) |
			(b2 & 0b0011'1111)
		);

		result = 3;
	}

	// 4 byte sequence
	else if ((b0 & 0b1111'1000) == 0b1111'0000) {
		// incomplete character
		if (string_size < 4)
			return UtfRes_set(UtfRes_ErrIncomplete);

		auto const b1 = string[1];
		auto const b2 = string[2];
		auto const b3 = string[3];

		// invalid continuation bytes
		if (
			((b1 & 0b1100'0000) != 0b1000'0000) ||
			((b2 & 0b1100'0000) != 0b1000'0000) ||
			((b3 & 0b1100'0000) != 0b1000'0000)
		)
			return UtfRes_set(UtfRes_ErrInvalid);

		code = (u32)(
			((b0 & 0b0000'0111) << 18) |
			((b1 & 0b0011'1111) << 12) |
			((b2 & 0b0011'1111) << 6) |
			(b3 & 0b0011'1111)
		);

		result = 4;
	}

	// invalid lead byte
	else {
		return UtfRes_set(UtfRes_ErrInvalid);
	}

	*out_code = code;
	return result;
}

i32 utf16le_write(u32 code, u16 *out_string, usize capacity) {
	#if !CPU_LE
		#error "unsupported architecture"
	#endif

	if (capacity == 0)
		return 0;

	if (code < 0xffff) { // BMP characters
		// invalid reserved characters
		if (code >= 0xd800 && code <= 0xdfff)
			return UtfRes_set(UtfRes_ErrInvalid);

		*out_string = (u16)code;
		return 1;
	}

	// invalid characters
	if (code > 0x10ffff)
		return UtfRes_set(UtfRes_ErrInvalid);

	if (capacity < 2)
		return 0;

	code -= 0x10000;

	out_string[0] = (u16)(0xd800 | (code >> 10));
	out_string[1] = (u16)(0xdc00 | (code & 0x3ff));

	return 2;
}

typedef struct {
	i32 in;
	union {
		i32 out;
		i32 res;
	};
} UtfConvRes;

UtfConvRes utf8_conv_utf16le(
	const u8 *string, usize string_size,
	u16 *out_string, usize capacity
) {
	#if LIBSILVER_SAFE
		if (string_size > i32_max) string_size = i32_max;
		if (capacity > i32_max) capacity = i32_max;
	#endif

	auto in_it = string;
	auto in_size = string_size;

	auto out_it = out_string;
	auto out_size = capacity;

	while (true) {
		u32 code;
		auto const read_res = utf8_read(in_it, in_size, &code);
		if (read_res == 0)
			goto quit;
		if (read_res < -1)
			return (UtfConvRes) { .res = read_res };

		in_it += (usize)read_res;
		in_size -= (usize)read_res;

		auto const write_res = utf16le_write(code, out_it, out_size);
		if (write_res == 0)
			goto quit;
		if (write_res < -1)
			return (UtfConvRes) { .res = write_res };

		out_it += (usize)write_res;
		out_size -= (usize)write_res;
	}

	quit:;
	return (UtfConvRes) {
		.in = (i32)(string_size - in_size),
		.out = (i32)(capacity - out_size)
	};
}
