#include "DG409.h"
#include "output.h"

#define DG409_A0 0
#define DG409_A1 1
#define DG409_1  2 
#define DG409_2  3
#define DG409_3  4

#define U1 0
#define U2 1
#define U3 2

#define CH1 0
#define CH2 1
#define CH3 2
#define CH4 3

/*****************************************************************************/
int32_t select_DG409(unsigned int uId,unsigned int ch_id)
{

	switch(uId){
	case U1:
		set_DG409 (DG409_2, 0);
		set_DG409 (DG409_3, 0);

		set_DG409 (DG409_1, 1);
		break;
	case U2:
		set_DG409 (DG409_1, 0);
		set_DG409 (DG409_3, 0);

		set_DG409 (DG409_2, 1);
		break;
	case U3:
		set_DG409 (DG409_2, 0);
		set_DG409 (DG409_1, 0);

		set_DG409 (DG409_3, 1);
		break;
	}

	switch(ch_id){
	case CH1:
		set_DG409 (DG409_A0, 0);
		set_DG409 (DG409_A1, 0);
		break;
	case CH2:
		set_DG409 (DG409_A0, 1);
		set_DG409 (DG409_A1, 0);
		break;
	case CH3:
		set_DG409 (DG409_A0, 0);
		set_DG409 (DG409_A1, 1);
		break;
	case CH4:
		set_DG409 (DG409_A0, 1);
		set_DG409 (DG409_A1, 1);
		break;
	}

	return 0;
}

int32_t select_DG409_channel(unsigned int A0,unsigned int A1)
{
	set_DG409 (DG409_A0, A0);
	set_DG409 (DG409_A1, A1);

	return 0;
}
/*****************************************************************************/
int32_t select_DG409_1(void)
{
	set_DG409 (DG409_2, 0);
	set_DG409 (DG409_3, 0);

	set_DG409 (DG409_1, 1);
	return 0;
}
/*****************************************************************************/
int32_t select_DG409_2(void)
{
	set_DG409 (DG409_1, 0);
	set_DG409 (DG409_3, 0);

	set_DG409 (DG409_2,1);
	return 0;
}
/*****************************************************************************/
int32_t select_DG409_3(void)
{
	set_DG409 (DG409_1, 0);
	set_DG409 (DG409_2, 0);

	set_DG409 (DG409_3, 1);
	return 0;
}

/*****************************************************************************/
void set_channel(unsigned int channel_Id)
{
	switch(channel_Id)
	{
	case CELL_1:
		//		select_DG409_channel(0,0);
		//		select_DG409_3();
		select_DG409(U2, CH2);

		break;

	case CELL_2:
		//		select_DG409_channel(1,0);
		//		select_DG409_3();
		select_DG409(U2, CH1);
		break;

	case CELL_3:
		//		select_DG409_channel(0,1);
		//		select_DG409_3();
		select_DG409(U3, CH4);
		break;

	case CELL_4:
		//		select_DG409_channel(1,1);
		//		select_DG409_3();
		select_DG409(U3, CH3);
		break;

	case CELL_5:
		//		select_DG409_channel(0,0);
		//		select_DG409_2();
		select_DG409(U3, CH2);
		break;

	case CELL_6:
		//		select_DG409_channel(1,0);
		//		select_DG409_2();
		select_DG409(U3, CH1);
		break;

	case CRES_1:
		select_DG409(U2, CH3); // 100E
		break;

	case CRES_2:
		select_DG409(U1, CH1); // 270E
		break;

	case CRES_3:
		select_DG409(U1, CH2); // 2000E
		break;

	case CRES_4:
		select_DG409(U1, CH3); // 20000E
		break;

	case CRES_5:
		select_DG409(U2, CH4); // 100000E
		break;

	case CRES_6:
		select_DG409(U1, CH4); // 200000E
		break;

	default:

		break;
	}
}

/*****************************************************************************/
