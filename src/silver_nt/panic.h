void os_panic_write(ConstPtr message, usize size) {
	auto const hnd = GetStdHandle(STD_ERROR_HANDLE);
	if (hnd == INVALID_HANDLE_VALUE)
		__builtin_trap();

	DWORD mode;
	if (GetConsoleMode(hnd, &mode)) {
		auto const res = nt_writeconsole(hnd, message, size);
		if (res)
			__builtin_trap();

	} else {
		auto const res = WriteFile(hnd, message, (DWORD)size, nullptr, nullptr);
		if (!res)
			__builtin_trap();
	}
}

[[noreturn]] void os_panic() {
	__builtin_trap();
}
