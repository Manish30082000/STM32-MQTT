/*
 * ModeSwitch.h
 *
 *  Created on: Jul 14, 2025
 *      Author: KunalSuryawanshi
 */

#ifndef LIB_MODESWITCH_MODESWITCH_H_
#define LIB_MODESWITCH_MODESWITCH_H_

enum ControlMode {
    MODE_AUTO,
    MODE_MANUAL,
    MODE_APP
};

class ModeSwitch {
public:
	ModeSwitch();
	virtual ~ModeSwitch();
    void init();
    ControlMode getMode();
};

#endif /* LIB_MODESWITCH_MODESWITCH_H_ */
