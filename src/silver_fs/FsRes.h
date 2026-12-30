ENUM_GENERATE(FsRes, u8,
	Ok,
	ErrInvalidPath,
	ErrPathOverflow,
	ErrInvalidFileMode,
	ErrInvalidMappingMode,
	ErrPermission,
	ErrNotFound,
	ErrConv,
	ErrUnknown,
	Aux
)

PANIC_RES_GENERATE(FsRes, FsRes_str)
ASSERT_RES_GENERATE(FsRes)

#define FsRes_ASSERT(res) ASSERT_RES(FsRes, res)

#define FsRes_FWD(res) ({ \
	FsRes const res__ = (res); \
	if (res__) RETURN(res__); \
})
