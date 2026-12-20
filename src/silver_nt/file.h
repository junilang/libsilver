HANDLE nt_stdin = INVALID_HANDLE_VALUE;
HANDLE nt_stdout = INVALID_HANDLE_VALUE;
HANDLE nt_stderr = INVALID_HANDLE_VALUE;

Sink Stdout;
Sink Stderr;

[[gnu::constructor(110)]] void nt_get_std_handles__ctor() {
	nt_stdin = GetStdHandle(STD_INPUT_HANDLE);
	if (nt_stdin == INVALID_HANDLE_VALUE)
		os_panic();

	nt_stdout = GetStdHandle(STD_OUTPUT_HANDLE);
	if (nt_stdout == INVALID_HANDLE_VALUE)
		os_panic();

	nt_stderr = GetStdHandle(STD_ERROR_HANDLE);
	if (nt_stderr == INVALID_HANDLE_VALUE)
		os_panic();

	DWORD mode;
	if (GetConsoleMode(nt_stdout, &mode)) {
		Stdout = NtConsoleSink_asSink((i32)(iword)nt_stdout);
	} else {
		Stdout = NtFileSink_asSink((i32)(iword)nt_stdout);
	}

	if (GetConsoleMode(nt_stdout, &mode)) {
		Stderr = NtConsoleSink_asSink((i32)(iword)nt_stderr);
	} else {
		Stderr = NtFileSink_asSink((i32)(iword)nt_stderr);
	}
}

Sink os_panic_sink() {
	return Stderr;
}

Sink os_stdout_sink() {
	return Stdout;
}

Sink os_stderr_sink() {
	return Stderr;
}
