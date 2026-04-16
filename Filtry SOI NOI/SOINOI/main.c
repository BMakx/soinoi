#include <csl.h>
#include <csl_irq.h>

#include <stdio.h>
#include <math.h>
#include "signals.h"
#include "mcbsp.h"
#include "filters.h"
//deklaracja wskaznika do tablicy obslugi przerwan (16 blokow po 8 rozkazow)
extern far void IRQ_service(void);

//volatile Int16 left[16];
//volatile Int16 right[16];

void main()
{
	Int16 data;
	signal_err(0);
	CSL_init();
	IRQ_resetAll();
	IRQ_setVecs(IRQ_service);

	setupMCBSP(); //konfigurowanie portu szeregowego
	IRQ_nmiEnable();
	IRQ_globalEnable();

	Int16 is_left = 1;       // Flaga: 1 dla lewego, 0 dla prawego
	Int16 x = 0;



	while(1)
	{
		while(circ_get(&input,&data));
		if(is_left) {

			data = FIR(data);
			is_left = 0;        // Nastêpna próbka bêdzie z prawego

		}
		else {

//		    right[x] = data;    // Zapis do prawego
			is_left = 1;        // Nastêpna próbka bêdzie z lewego
//			x++;                // Zwiêkszamy indeks DOPIERO, gdy uzupe³nimy L i R
			data= data;

		}
		while(circ_put(&output,data));
	}
}
