// A race with other machines.
// File name: inferred (class with vtable 0x6632cc).
#ifndef NETWORKRACE_H
#define NETWORKRACE_H

#include "Array.h"
#include "Car.h"
#include "Network.h"
#include "Race.h"

#pragma pack(push, 1)

// name: inferred - damage of the car of a player, 0x490430 sends it
struct CarDamageMessage : public NetworkMessage
{
	explicit CarDamageMessage(unsigned char player) : NetworkMessage(0x6C, 0x14) { m_player = player; }

	unsigned char m_player;	// +0x02
	CarDamageData m_damage;	// +0x03
};

#pragma pack(pop)

// name: inferred - made by StartLevel in the game modes HOST and JOIN
// VTABLE: FLATOUT 0x006632cc
// INSTANCE: FLATOUT 0x0048fda0 ??_GNetworkRace@@UAEPAXI@Z
// INSTANCE: FLATOUT 0x00663308 ??_7?$MemberHandler@VNetworkRace@@@@6B@
// INSTANCE: FLATOUT 0x00490940 ?Handle@?$MemberHandler@VNetworkRace@@@@UAEXPBUNetworkMessage@@ABUMessageSender@@@Z
// INSTANCE: FLATOUT 0x00490950 ?IsEqual@?$MemberHandler@VNetworkRace@@@@UBE_NABVMessageHandler@@@Z
// INSTANCE: FLATOUT 0x00490980 ?GetReceiver@?$MemberHandler@VNetworkRace@@@@UBEPAXXZ
// INSTANCE: FLATOUT 0x00490990 ??$RemoveHandler@VNetworkRace@@@NetworkManager@@QAEXPAVNetworkRace@@P81@AEXPBUNetworkMessage@@ABUMessageSender@@@Z@Z
class NetworkRace : public Race
{
public:
	NetworkRace();							// 0x0048fd40
	virtual ~NetworkRace() { m_network->RemoveHandler(this, &NetworkRace::OnMessage); }
	virtual void Update(int timeStep);		// 0x0048fe00
	virtual void Unk10(int a);				// 0x0048fe40
	virtual void Unk14();					// 0x00490190
	virtual void Restart(int a);			// 0x004900c0
	virtual void Unk28();					// 0x00490760
	virtual int Unk2C();					// 0x004907f0
	virtual void Unk30();					// 0x00490390

	void UpdateNetwork();					// 0x00490430
	void OnMessage(const NetworkMessage *message, const MessageSender &sender);	// 0x00490a10
	void OnCar(const CarMessage *message);						// 0x00490a70
	void OnCarDamage(const CarDamageMessage *message);			// 0x00490ab0
	void OnCountdown(const CountdownMessage *message);			// 0x00490af0
	void OnRagdoll(const RagdollMessage *message);				// 0x00490b60

	bool m_loaded;							// +0x1E3C0, name: inferred - the message 0x6a was sent
	Array<int> m_unk1E3C4;					// +0x1E3C4, both only get constructed and freed, the type of the elements is not known
	Array<int> m_unk1E3D0;					// +0x1E3D0
	int m_unk1E3DC;							// +0x1E3DC, number of frames
	int m_unk1E3E0;							// +0x1E3E0, time until m_loaded is set
	int m_unk1E3E4[3];						// +0x1E3E4
};

#endif
