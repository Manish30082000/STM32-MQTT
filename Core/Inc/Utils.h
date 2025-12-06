/*
 * Utils.h
 *
 *  Created on: Jul 14, 2025
 *      Author: KunalSuryawanshi
 */

#ifndef INC_UTILS_H_
#define INC_UTILS_H_

#include "main.h"

#define delay(x) HAL_Delay(x)

typedef enum {
	RET_OK	 	= 0,
	RET_FAIL 	= 1,
	RET_TIMEOUT = 2,
} STATUS;

#endif /* INC_UTILS_H_ */
