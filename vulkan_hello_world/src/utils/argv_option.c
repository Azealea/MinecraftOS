#include "argv_option.h"

#include <getopt.h>
#include <stdio.h>

#include "utils/utils.h"

#define XOPTIONS(X)                                                                      \
    X("help", 'h', no_argument, "print help")                                            \
    X("load", 'l', required_argument, "load world from file")                            \
    X("save", 's', required_argument, "save world on path")                              \
    X("map", 'm', required_argument, "load && save, equivalent of using both -l and -s")

static void print_help(void)
{
#define XOPTIONS_FN(LONG, SHORT, ARG_REQ, DESC)                                          \
    do                                                                                   \
    {                                                                                    \
        printf("-%c", SHORT);                                                            \
        if ((LONG)[0] != '\0')                                                           \
        {                                                                                \
            printf(", --%s", LONG);                                                      \
            if (ARG_REQ == required_argument)                                            \
            {                                                                            \
                printf("=ARG");                                                          \
            }                                                                            \
        }                                                                                \
        printf("\n\t%s.\n", DESC);                                                       \
    } while (0);
    XOPTIONS(XOPTIONS_FN)
#undef XOPTIONS_FN
}

static const char* build_optstring(void)
{
#define XOPTIONS_FN(LONG, SHORT, ARG_REQ, DESC) +1
    static char optstring[2 * (0 XOPTIONS(XOPTIONS_FN)) + 1];
#undef XOPTIONS_FN

    char* out = optstring;
#define XOPTIONS_FN(LONG, SHORT, ARG_REQ, DESC)                                          \
    *out++ = SHORT;                                                                      \
    if (ARG_REQ == required_argument)                                                    \
    {                                                                                    \
        *out++ = ':';                                                                    \
    }
    XOPTIONS(XOPTIONS_FN)
#undef XOPTIONS_FN
    *out = '\0';
    return optstring;
}

struct argv_option parse_options(int argc, char** argv)
{
    static struct option long_options[] = {
#define XOPTIONS_FN(LONG, SHORT, ARG_REQ, DESC) {LONG, ARG_REQ, 0, SHORT},
        XOPTIONS(XOPTIONS_FN)
#undef XOPTIONS_FN
            {0},
    };

    struct argv_option res = {0};

    const char* optstring = build_optstring();

    int c;
    while ((c = getopt_long(argc, argv, optstring, long_options, nullptr)) != -1)
    {
        switch (c)
        {
        case 's':
            res.save_to = optarg;
            break;
        case 'l':
            res.load_from = optarg;
            break;
        case 'm':
            res.load_from = optarg;
            res.save_to = optarg;
            break;
        default:
            print_help();
            ASSERT(false, "learn your option young man");
            break;
        }
    }
    return res;
}
