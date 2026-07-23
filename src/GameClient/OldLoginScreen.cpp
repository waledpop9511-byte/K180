#include "pch.h"
#include "OldLoginScreen.h"
#include "MemoryUtility.h"

class Vec3
{
public:
	float X;
	float Y;
	float Z;
};

class Keyframe
{
public:
	float time;
	Vec3 position;
	Vec3 rotation;
	float distance;
};

struct Character3D {
	Vec3 location;
	float rotation;
};


#define CLIENT_OFFSET(offset) (0x400000 + offset)

#define PATCH_BYTE(offset, value) MEMUTIL_WRITE_VALUE(BYTE, offset, value)

#define STATIC_CONSTRUCTOR_LIST_START		0x0098065C
#define STATIC_CONSTRUCTOR_LIST_END			0x00981800
#define CLIENT_IMAGE_BASE					0x400000



//=============================================================
#define CHARSEL_CREATE 744
#define CHARSEL_INTRO 743
#define CHARSEL_CHARPOS_1 747
#define CHARSEL_CHARPOS_2 748


#define CHARSEL_KEYFRAME_START CLIENT_OFFSET(0xAC2D88)
#define CHARSEL_KEYFRAME_END CLIENT_OFFSET(0xAC2DA8)


#define CHARSEL_KEYFRAME_CREATE_1 CLIENT_OFFSET(0xAC2DC8)
#define CHARSEL_KEYFRAME_CREATE_2 CLIENT_OFFSET(0xAC2DE8)
#define CHARSEL_KEYFRAME_CREATE_3 CLIENT_OFFSET(0xAC2E08)
#define CHARSEL_KEYFRAME_CREATE_4 CLIENT_OFFSET(0xAC2E28)

#define CHARSEL_CHARACTER_POSITION_1 CLIENT_OFFSET(0xAC2E48)
#define CHARSEL_CHARACTER_POSITION_2 CLIENT_OFFSET(0xAC2E58)

#define CHARSEL_RAW_LIZARD_Z CLIENT_OFFSET(0x9D7DF8)

#define CHARSEL_RAW_CHINESE_Z CLIENT_OFFSET(0x9D7DFC)
#define CHARSEL_RAW_CHINESE_X CLIENT_OFFSET(0x9D7E00)

#define CHARSEL_RAW_EUROPE_Z  CLIENT_OFFSET(0x9D7E28)
#define CHARSEL_RAW_EUROPE_X  CLIENT_OFFSET(0x9D7E7C)

#define CHARSEL_RAW_CRATE_Z   CLIENT_OFFSET(0x9D7E80)
#define CHARSEL_RAW_CRATE_Y   CLIENT_OFFSET(0x9D7E84)
#define CHARSEL_RAW_CRATE_X   CLIENT_OFFSET(0x9D7EA0)

#define CHARSEL_CHARACTER_POSITION_YOFFSET CLIENT_OFFSET(0x9D7C98)

//=============================================================





typedef void(__stdcall* STATIC_CONSTRUCTOR_T)(void);

static void OverrideClientStaticConstructor(int nID, STATIC_CONSTRUCTOR_T pfn)
{
	//seems that we don't need to addr image base for sro_client !
	STATIC_CONSTRUCTOR_T* pConstructors = reinterpret_cast<STATIC_CONSTRUCTOR_T*>(
		CLIENT_IMAGE_BASE + STATIC_CONSTRUCTOR_LIST_START
		);

	DWORD dwOldProtect = 0;
	VirtualProtect(&pConstructors[nID], sizeof(STATIC_CONSTRUCTOR_T*), PAGE_EXECUTE_READWRITE, &dwOldProtect);

	pConstructors[nID] = pfn;
}

void __stdcall MyStaticConstructor_Intro(void)
{
	Keyframe* intro_start = (Keyframe*)CHARSEL_KEYFRAME_START;

	intro_start->position.X = 486.626f;
	intro_start->position.Y = 10.3903f;
	intro_start->position.Z = 224.418f;

	intro_start->rotation.X = 0.099325f;
	intro_start->rotation.Y = 0.752854f;
	intro_start->rotation.Z = 0;

	intro_start->distance = 80.0f;
	intro_start->time = 0; // time is preset and ignored



	Keyframe* intro_end = (Keyframe*)CHARSEL_KEYFRAME_END;

	intro_end->position.X = 502.171f;
	intro_end->position.Y = 8.12451f;
	intro_end->position.Z = 241.01f;

	intro_end->rotation.X = 0.099325f;
	intro_end->rotation.Y = 0.752854f;
	intro_end->rotation.Z = 0;

	intro_end->distance = 80.0f;
	intro_end->time = 5.0f; // time is preset and ignored
}

void __stdcall MyStaticConstructor_CharCreate(void)
{
	Keyframe* create_1 = (Keyframe*)CHARSEL_KEYFRAME_CREATE_1;

	create_1->position.X = 502.171f;
	create_1->position.Y = 8.12451f;
	create_1->position.Z = 241.01f;

	create_1->rotation.X = 0.099325f;
	create_1->rotation.Y = 0.752854f;
	create_1->rotation.Z = 0;

	create_1->distance = 80.0f;
	create_1->time = 0.0f; // time is preset and ignored


	Keyframe* create_2 = (Keyframe*)CHARSEL_KEYFRAME_CREATE_2;

	create_2->position.X = 504.531f;
	create_2->position.Y = 8.12451f;
	create_2->position.Z = 235.514f;

	create_2->rotation.X = 0.099325f;
	create_2->rotation.Y = 1.16525f;
	create_2->rotation.Z = 0;

	create_2->distance = 80.0;
	create_2->time = 6.0f; // time is preset and ignored


	Keyframe* create_3 = (Keyframe*)CHARSEL_KEYFRAME_CREATE_3;

	create_3->position.X = 478.134f;
	create_3->position.Y = 10.7672f;
	create_3->position.Z = 231.172f;

	create_3->rotation.X = 0.099325f;
	create_3->rotation.Y = 1.33341f;
	create_3->rotation.Z = 0;

	create_3->distance = 80.0f;
	create_3->time = 10.0f; // time is preset and ignored


	Keyframe* create_4 = (Keyframe*)CHARSEL_KEYFRAME_CREATE_4;

	create_4->position.X = 376.72f;
	create_4->position.Y = 7.73251f;
	create_4->position.Z = 204.31f;

	create_4->rotation.X = 0.8f;
	create_4->rotation.Y = 0.8088f;
	create_4->rotation.Z = 0;

	create_4->distance = 6.7f;
	create_4->time = 15.0f; // time is preset and ignored
}

void __stdcall MyStaticConstructor_CharSelect1(void)
{
	Character3D* character = (Character3D*)CHARSEL_CHARACTER_POSITION_1;

	character->location.X = 460.835f;
	character->location.Y = 0.626249f;
	character->location.Z = 233.131f;

	character->rotation = -0.95493f;
}

void __stdcall MyStaticConstructor_CharSelect2(void)
{
	Character3D* character = (Character3D*)CHARSEL_CHARACTER_POSITION_2;

	character->location.X = 490.574f;
	character->location.Y = 0.985927f;
	character->location.Z = 194.903f;

	character->rotation = -0.827606f;
}

//fuck this shit, need to improve later


void ApplyStaticPatches(void)
{
	//idols start
	PATCH_BYTE(0x400000 + 0x0098ADC6, 0xA0);
	PATCH_BYTE(0x400000 + 0x009D7DF0, 0x00);
	PATCH_BYTE(0x400000 + 0x009D7DF1, 0x00);
	PATCH_BYTE(0x400000 + 0x009D7DF2, 0xA0);
	PATCH_BYTE(0x400000 + 0x009D7DF4, 0x00);
	PATCH_BYTE(0x400000 + 0x009D7DF5, 0x00);
	PATCH_BYTE(0x400000 + 0x009D7DF6, 0xA0);
	PATCH_BYTE(0x400000 + 0x009D7DF8, 0x00);
	PATCH_BYTE(0x400000 + 0x009D7DF9, 0x00);
	PATCH_BYTE(0x400000 + 0x009D7DFA, 0xBE);
	PATCH_BYTE(0x400000 + 0x009D7DFC, 0x00);
	PATCH_BYTE(0x400000 + 0x009D7DFD, 0x00);
	PATCH_BYTE(0x400000 + 0x009D7DFE, 0x50);
	PATCH_BYTE(0x400000 + 0x009D7DFF, 0x43);
	PATCH_BYTE(0x400000 + 0x009D7E00, 0x00);
	PATCH_BYTE(0x400000 + 0x009D7E01, 0x40);
	PATCH_BYTE(0x400000 + 0x009D7E02, 0xBE);
	PATCH_BYTE(0x400000 + 0x009D7E28, 0x00);
	PATCH_BYTE(0x400000 + 0x009D7E29, 0x00);
	PATCH_BYTE(0x400000 + 0x009D7E2A, 0x4F);
	PATCH_BYTE(0x400000 + 0x009D7E2B, 0x43);
	PATCH_BYTE(0x400000 + 0x009D7E7E, 0xBD);
	PATCH_BYTE(0x400000 + 0x009D7E84, 0xF0);
	PATCH_BYTE(0x400000 + 0x009D7E85, 0x85);
	PATCH_BYTE(0x400000 + 0x009D7E86, 0xF7);
	PATCH_BYTE(0x400000 + 0x009D7E87, 0x40);

	//idols end
	//idols animations start
	PATCH_BYTE(0x400000 + 0x009D7CFC, 0xE3);
	PATCH_BYTE(0x400000 + 0x009D7CFD, 0x68);
	PATCH_BYTE(0x400000 + 0x009D7CFE, 0x4E);
	PATCH_BYTE(0x400000 + 0x009D7CFF, 0x43);
	PATCH_BYTE(0x400000 + 0x009D7D00, 0x00);
	PATCH_BYTE(0x400000 + 0x009D7D01, 0x00);
	PATCH_BYTE(0x400000 + 0x009D7D02, 0xA0);
	PATCH_BYTE(0x400000 + 0x009D7D03, 0x41);
	PATCH_BYTE(0x400000 + 0x009D7D05, 0x00);
	PATCH_BYTE(0x400000 + 0x009D7D06, 0xB9);
	PATCH_BYTE(0x400000 + 0x009D7D08, 0xE3);
	PATCH_BYTE(0x400000 + 0x009D7D09, 0x68);
	PATCH_BYTE(0x400000 + 0x009D7D0A, 0x4E);
	PATCH_BYTE(0x400000 + 0x009D7D0B, 0x43);
	PATCH_BYTE(0x400000 + 0x009D7D0C, 0x00);
	PATCH_BYTE(0x400000 + 0x009D7D0D, 0x00);
	PATCH_BYTE(0x400000 + 0x009D7D0E, 0xA0);
	PATCH_BYTE(0x400000 + 0x009D7D0F, 0x41);
	PATCH_BYTE(0x400000 + 0x009D7D10, 0x00);
	PATCH_BYTE(0x400000 + 0x009D7D11, 0x00);
	PATCH_BYTE(0x400000 + 0x009D7D12, 0xB9);
	//idols anim end
	//CharSelect Distance
	PATCH_BYTE(0x00D8AD3E, (BYTE)0x70417C87);
	//CharSelect Distance end
	//Region start
	PATCH_BYTE(0x400000 + 0x009D7CA6, 0x00);
	PATCH_BYTE(0x400000 + 0x009D7CA7, 0x00);
	PATCH_BYTE(0x400000 + 0x009D601E, 0x00);
	PATCH_BYTE(0x400000 + 0x009D601F, 0x00);
	PATCH_BYTE(0x400000 + 0x0045F4FD, 0xBC);
	PATCH_BYTE(0x400000 + 0x0045F4FE, 0x5F);
	//region end
}

void COldLoginScreen::Setup()
{
	OverrideClientStaticConstructor(CHARSEL_INTRO, MyStaticConstructor_Intro);
	OverrideClientStaticConstructor(CHARSEL_CREATE, MyStaticConstructor_CharCreate);
	OverrideClientStaticConstructor(CHARSEL_CHARPOS_1, MyStaticConstructor_CharSelect1);
	OverrideClientStaticConstructor(CHARSEL_CHARPOS_2, MyStaticConstructor_CharSelect2);

	MEMUTIL_WRITE_VALUE(double, CHARSEL_CHARACTER_POSITION_YOFFSET, 0);

	//Old sector bs.
	ApplyStaticPatches();
}