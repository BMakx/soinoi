#include <csl.h>
#include <csl_irq.h>

#include "signals.h"
#include "mcbsp.h"
#include "filters.h"

extern far void IRQ_service(void);

void main()
{
	Int16 data;
	int is_left = 1;

	signal_err(0);
	CSL_init();
	IRQ_resetAll();
	IRQ_setVecs(IRQ_service);

	setupMCBSP();

	IRQ_nmiEnable();
	IRQ_globalEnable();

	while(1)
	{
		if(circ_get(&input, &data) == 0)
		{
			data = FIR(data, is_left ? 0 : 1);
			while(circ_put(&output, data));
			is_left = !is_left;
		}
	}
}
