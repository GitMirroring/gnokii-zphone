/*
 * Copyright 2003 Pavel Machek <pavel@ucw.cz>,
 *
 * Distribute under GPLv2
 */

#include <qpe/qpeapplication.h>
#include <qpushbutton.h>
#include <qlabel.h>
#include <qvariant.h>
#include <qprogressbar.h>
#include <qdialog.h>
#include <qtimer.h>

#include "gnokii.h"
#include "mainwin.ui.h"

static struct gn_statemachine state;

void mainwin::refresh()
{
	float rflevel = -1, batterylevel = -1;
	gn_rf_unit rfunit = GN_RF_Arbitrary;
	gn_battery_unit battunit = GN_BU_Arbitrary;
	gn_data data;
	char buf[10240];

	gn_data_clear(&data);
	data.rf_unit = &rfunit;
	data.rf_level = &rflevel;
	data.battery_unit = &battunit;
	data.battery_level = &batterylevel;

	if (gn_sm_functions(GN_OP_GetRFLevel, &data, &state) == GN_ERR_NONE) {
		sprintf(buf, "Signal: %d", (int) rflevel);
		signal_label->setText(buf);
		signal_bar->setProgress((int) rflevel);
	}

	if (gn_sm_functions(GN_OP_GetBatteryLevel, &data, &state) == GN_ERR_NONE) {
		battery_label->setText("Battery:");
		battery_bar->setProgress((int) batterylevel);
	}
}

int main(int argc, char **argv)
{
	static char *bindir;

	QPEApplication a( argc, argv );

	if (gn_cfg_read(&bindir) >= 0)
		if (gn_cfg_phone_load("", &state))
			if (gn_gsm_initialise(&state) == GN_ERR_NONE)
				{}

	mainwin *d = new mainwin();
	a.setMainWidget( d ); d->show(); d->refresh(); return a.exec();

}
    
