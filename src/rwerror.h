namespace rw {

struct Error
{
	uint32 plugin;
	uint32 code;
};

void setError(Error *e);
Error *getError(Error *e);

template<typename... Args>
inline uint32 errorCode(uint32 arg_code, Args...) {

	return arg_code;
}
char *dbgsprint(uint32 code, ...);

/* ecode is supposed to be in format "(errorcode, printf-arguments..)" */
#define RWERROR(ecode) do{          \
	rw::Error _e;                   \
	_e.plugin = PLUGIN_ID;      \
	_e.code = rw::errorCode ecode; \
	fprintf(stderr, "%s:%d: ", __FILE__, __LINE__); \
	fprintf(stderr, "%s\n", rw::dbgsprint ecode);       \
	rw::setError(&_e);              \
}while(0)

}
