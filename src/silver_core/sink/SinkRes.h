ENUM_GENERATE(SinkRes, u8,
	Ok,
	Partial,
	Locked,
	NotLocked,
	ErrInvalidReq,
	ErrInvalidAux,
	ErrInvalidSpec,
	ErrInvalidValue,
	ErrOverflow,
	ErrConv,
	ErrUnsupported,
	ErrUnimplemented,
	ErrUnknown,
	Aux,
)

PANIC_RES_GENERATE(SinkRes, SinkRes_str)
ASSERT_RES_GENERATE(SinkRes)

#define SinkRes_ASSERT(res) ASSERT_RES(SinkRes, res)

#define SinkRes_FWD(res) ({ \
	SinkRes const res__ = (res); \
	if (res__) RETURN(res__); \
})
