/*
 * msg.h
 *
 *  Created on: Jun 16, 2026
 *      Author: yasmine
 */

#ifndef MSG_H_
#define MSG_H_
#include <sys/iomsg.h>

#define SQR_MSG_TYPE (_IO_MAX + 1)

typedef struct {
	uint16_t msg_type;
	double sqr_of_num;
}sqr_msg_t;

#endif /* MSG_H_ */
