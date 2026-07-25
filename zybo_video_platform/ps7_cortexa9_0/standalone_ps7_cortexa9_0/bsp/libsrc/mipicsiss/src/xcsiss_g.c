#include "xcsiss.h"

XCsiSs_Config XCsiSs_ConfigTable[] __attribute__ ((section (".drvcfg_sec"))) = {

	{
		"xlnx,mipi-csi2-rx-subsystem-6.0", /* compatible */
		0x43c00000, /* reg */
		0x43c00fff, /* xlnx,highaddr */
		0x2, /* xlnx,cmn-num-lanes */
		0x1, /* xlnx,cmn-num-pixels */
		0x2a, /* xlnx,cmn-pxl-format */
		0x4, /* xlnx,cmn-vc */
		0x800, /* xlnx,csi-buf-depth */
		0x0, /* xlnx,csi-emb-non-img */
		0x0, /* xlnx,dpy-en-reg-if */
		0x320, /* xlnx,dpy-line-rate */
		0x1, /* xlnx,csi-en-crc */
		0x0, /* xlnx,csi-en-activelanes */
		0x0, /* xlnx,en-csi-v2 */
		0x2, /* xlnx,dphy-lanes */
		0x1, /* csirx-present */
		0x43c00000, /* csirx-connected */
		0x0, /* mipi-dphy-present */
		0x0, /* mipi-dphy-connected */
		0x0, /* rxphy-present */
		0x0, /* rxphy-connected */
		0xffff, /* interrupts */
		0xffff /* interrupt-parent */
	},
	 {
		 NULL
	}
};