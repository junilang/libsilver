extern Ptr memcpy(Ptr dst, ConstPtr src, usize size);
extern Ptr memmove(Ptr dst, ConstPtr src, usize size);
extern Ptr memset(Ptr dst, int val, usize size);
extern int memcmp(ConstPtr a, ConstPtr b, usize size);
extern usize strlen(Str str);

#if BUILD_NOLIBC && !LSP
	#error "unimplemented"
#endif
