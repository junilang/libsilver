ENUM_GENERATE(AlcRes, u16,
	Ok,
	Locked,
	NotLocked,
	ErrInvalidSize,
	ErrInvalidAlign,
	ErrInvalidReq,
	ErrInvalidAux,
	ErrInvalidMem,
	ErrOverflow,
	ErrNoMemory,
	ErrInternal,
	ErrUnsupported,
	ErrUnimplemented,
	ErrUnknown,
	Aux
)

constexpr auto AlcRes_max = 4095;
static_assert(u16_max > AlcRes_max);

typedef UNIQUEPTR(AlcPtr);

constexpr AlcPtr AlcPtr_Ok = nullptr;

AlcPtr AlcPtr_setres(AlcRes res) {
	#if Alc_SAFE
		ASSERT(res <= AlcRes_max);
	#endif

	return (AlcPtr)(-(isize)res);
}

[[nodiscard]]
AlcRes AlcPtr_getres(AlcPtr ptr) {
	isize c = (isize)ptr;
	if (c <= -1 && c >= -AlcRes_max) {
		return (AlcRes)(-c);
	}
	return AlcRes_Ok;
}

PANIC_RES_GENERATE(AlcRes, AlcRes_str)
ASSERT_RES_GENERATE(AlcRes)

#define AlcRes_ASSERT(res) ASSERT_RES(AlcRes, res)

#define AlcRes_FWD(res) ({ \
	AlcRes const res__ = (res); \
	if (res__) RETURN(res__); \
})

#define AlcRes_FWDPTR(res) ({ \
	AlcRes const res__ = (res); \
	if (res__) RETURN(AlcPtr_setres(res__)); \
})

[[nodiscard]]
Ptr AlcPtr_unwrap_(AlcPtr ptr, ConstPtr func_name, ConstPtr header) {
	AlcRes_assert_(AlcPtr_getres(ptr), func_name, header);
	return (Ptr)ptr;
}

void AlcPtr_assert_(AlcPtr ptr, ConstPtr func_name, ConstPtr header) {
	AlcRes_assert_(AlcPtr_getres(ptr), func_name, header);
}

#define AlcPtr_UNWRAP(ptr) \
	AlcPtr_unwrap_(ptr, PANIC_HEADER("AlcPtr_UNWRAP(" #ptr "):"))

#define AlcPtr_ASSERT(ptr) \
	AlcPtr_assert_(ptr, PANIC_HEADER("AlcPtr_ASSERT(" #ptr "):"))

#define AlcPtr_FWD(ptr) ({ \
	AlcPtr const res_ptr__ = (ptr); \
	auto const res__ = AlcPtr_getres(res_ptr__); \
	if (res__) RETURN(res_ptr__); \
	(Ptr)res_ptr__; \
})

#define AlcPtr_FWDRES(ptr) ({ \
	AlcPtr const res_ptr__ = (ptr); \
	auto const res__ = AlcPtr_getres(res_ptr__); \
	if (res__) RETURN(res__); \
	(Ptr)res_ptr__; \
})
