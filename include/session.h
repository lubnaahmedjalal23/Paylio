#ifndef SESSION_H
#define SESSION_H

#include <time.h>

void sessionStart(void);

void sessionEnd(void);

void sessionRefresh(void);

const char *sessionGetToken(void);

int sessionIsActive(void);

/* Returns 1 if session expired */
int sessionExpired(void);

/* Returns seconds remaining */
int sessionTimeRemaining(void);

#endif