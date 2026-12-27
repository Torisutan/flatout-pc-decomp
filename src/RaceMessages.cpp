// The messages about the running race: each machine collects them in frames and passes on those of machines that cannot be reached.
// File name: inferred (0x4a3dc0..0x4a52f0 are neighbours and share the classes with the vtables 0x663f24 to 0x663f2c).
#include "Network.h"

Heap g_raceMessageHeap(0x400, 0x400);

// INSTANCE: FLATOUT 0x004a3e40 ??_GRaceMessages@@UAEPAXI@Z
// INSTANCE: FLATOUT 0x004a48e0 ??_GRaceMessageNode@@UAEPAXI@Z
// INSTANCE: FLATOUT 0x004a50f0 ??_GRaceMessageQueue@@UAEPAXI@Z

// FUNCTION: FLATOUT 0x004a3dc0
// name: inferred - constructor, sets the vtable 0x663f28. This machine is the first node
RaceMessages::RaceMessages(NetworkTransport *transport)
	: m_current(NULL), m_time(0), m_unk1A50(false), m_transport(transport)
{
	m_unk44.AddTo(this);
}

// FUNCTION: FLATOUT 0x004a3e60
// name: inferred - destructor, sets the vtable 0x663f28
RaceMessages::~RaceMessages()
{
	for (unsigned int i = 0; i < m_received.GetCount(); i++)
	{
		g_raceMessageHeap.Free(m_received[i]->m_message, m_received[i]->m_message->GetSize());
		delete m_received[i];
	}
	if (m_current)
		g_raceMessageHeap.Free(m_current, m_current->GetSize());
}

// FUNCTION: FLATOUT 0x004a3f70
// name: inferred - called before a race, tells the other machines the order of the nodes
void RaceMessages::Start()
{
	m_unk1A50 = true;
	m_time = 0;
	m_frame = 0;
	m_unk1B68 = false;
	m_unk1B69 = false;
	RaceStartMessage message;
	for (unsigned int i = 0; i < 12; i++)
	{
		if (i < m_nodes.GetCount())
			m_nodes[i]->Start();
		if (i < m_nodes.GetCount() && m_nodes[i]->m_connection)
			message.m_connections[i] = m_nodes[i]->GetConnectionId();
		else
			message.m_connections[i] = -1;
	}
	NetworkLock transport(g_network->m_transport);
	transport->SendToAll(g_noConnections, &message, 1);
}

// FUNCTION: FLATOUT 0x004a4040
// name: inferred - puts everything back to the start
void RaceMessages::Stop()
{
	{
		RaceTimeMessage message;
		for (int i = 0; i < 12; i++)
		{
			message.m_numFrames[i] = 0;
			message.Disconnected(i) = true;
		}
		NetworkLock transport(g_network->m_transport);
		transport->SendToAll(g_noConnections, &message, 1);
	}
	m_unk1A50 = false;
	m_time = 0;
	m_frame = 0;
	m_unk1B68 = false;
	m_current = NULL;
	m_received.Clear();
	m_unk1B69 = false;
	for (unsigned int i = 0; i < m_nodes.GetCount(); i++)
		m_nodes[i]->Stop();
	g_raceMessageHeap.FreeAll();
}

// FUNCTION: FLATOUT 0x004a4150
// name: inferred - sends the message 0x75 to all machines and to this one
void RaceMessages::SendUnk75()
{
	NetworkMessage message(0x75, 0);
	m_unk44.Receive(&message, -1, false);
	NetworkLock transport(g_network->m_transport);
	transport->SendToAll(g_noConnections, &message, 1);
}

// FUNCTION: FLATOUT 0x004a41b0
// name: inferred - takes the messages of the next frame when all machines have sent theirs
void RaceMessages::Update(int time)
{
	if (!m_unk1A50)
		return;
	SetTime(time);
	bool finished = true;
	unsigned int i;
	for (i = 0; i < m_nodes.GetCount(); i++)
	{
		if (!m_nodes[i]->m_lost && !m_nodes[i]->m_unk52C)
		{
			finished = false;
			break;
		}
	}
	if (finished && !m_unk1B69)
	{
		m_unk1B69 = true;
		NetworkMessage message(0x76, 0);
		m_unk44.Receive(&message, -1, false);
		NetworkLock transport(g_network->m_transport);
		transport->SendToAll(g_noConnections, &message, 1);
	}

	bool complete = true;
	for (i = 0; i < m_nodes.GetCount(); i++)
	{
		RaceMessageNode *node = m_nodes[i];
		if (!node->m_active)
			continue;
		if (node->m_lost && node->m_lostTime == -1)
			node->m_lostTime = m_frame * 500;
		if (node->m_numFrames > m_frame || node->m_lost)
			continue;
		complete = false;
		int connection = m_nodes[i]->m_relay;
		if (connection != -1)
		{
			int relay = FindNode(connection);
			const RaceNodeState &state = m_nodes[relay]->m_states[i];
			if ((state.m_disconnected && state.m_frame <= m_frame) || m_nodes[relay]->IsDisconnected())
				m_nodes[i]->SetRelay(-1);
		}
		if (m_nodes[i]->IsDisconnected() && !m_nodes[i]->m_lost && m_nodes[i]->m_relay == -1)
		{
			bool lost = true;
			unsigned int other = i + 1;
			if (other >= m_nodes.GetCount())
				other = 0;
			while (other != i)
			{
				if (m_nodes[other]->m_connection)
				{
					RaceNodeState state = m_nodes[other]->m_states[i];
					if (!m_nodes[other]->IsDisconnected() && !state.m_disconnected)
					{
						lost = false;
						if (state.m_frame > m_frame)
						{
							m_nodes[i]->SetRelay(m_nodes[other]->GetConnectionId());
							break;
						}
					}
				}
				other++;
				if (other >= m_nodes.GetCount())
					other = 0;
			}
			if (lost)
				m_nodes[i]->m_lost = true;
		}
	}
	if (!complete)
		return;

	bool running = false;
	for (i = 0; i < m_nodes.GetCount(); i++)
	{
		if (!m_nodes[i]->m_lost && (!m_nodes[i]->m_unk52D || m_nodes[i]->m_unk530 >= m_frame))
		{
			running = true;
			break;
		}
	}
	if (!running)
	{
		Stop();
		return;
	}

	bool received = false;
	for (i = 0; i < m_nodes.GetCount(); i++)
	{
		m_nodes[i]->SendToReceivers();
		int order = 0;
		for (NetworkMessage *message = m_nodes[i]->m_queue.GetNext(m_frame); message; message = m_nodes[i]->m_queue.GetNext(m_frame))
		{
			received = true;
			ReceivedMessage *entry = new ReceivedMessage;
			entry->m_order = order++;
			entry->m_message = message;
			m_received.Add(entry);
		}
	}
	if (received)
		qsort(m_received.m_begin, m_received.GetCount(), sizeof(ReceivedMessage *), Compare);
	m_frame++;
}

// FUNCTION: FLATOUT 0x004a4640
// name: inferred - takes a node out of the list
void RaceMessages::RemoveNode(RaceMessageNode *node)
{
	RaceMessageNode **position = m_nodes.Find(node);
	if (position != m_nodes.GetEnd())
		m_nodes.Remove(position);
}

// FUNCTION: FLATOUT 0x004a4690
// name: inferred - index of the node of a connection or -1. The first node is this machine
int RaceMessages::FindNode(int connection) const
{
	for (unsigned int i = 1; i < m_nodes.GetCount(); i++)
	{
		if (m_nodes[i]->m_connection->m_id == connection)
			return i;
	}
	return -1;
}

// FUNCTION: FLATOUT 0x004a46e0
// name: inferred - order for qsort: the last time first, 0x496560 takes the entries from the end. It takes the elements for
// ReceivedMessage and not for the pointers to them that 0x4a41b0 sorts
int RaceMessages::Compare(const void *a, const void *b)
{
	ReceivedMessage *first = (ReceivedMessage *)a;
	ReceivedMessage *second = (ReceivedMessage *)b;
	RaceMessage *firstMessage = (RaceMessage *)first->m_message;
	RaceMessage *secondMessage = (RaceMessage *)second->m_message;
	if (firstMessage->m_time != secondMessage->m_time)
		return firstMessage->m_time <= secondMessage->m_time ? 1 : -1;
	if (firstMessage->m_player > secondMessage->m_player)
		return -1;
	if (firstMessage->m_player < secondMessage->m_player)
		return 1;
	return first->m_order <= second->m_order ? 1 : -1;
}

// FUNCTION: FLATOUT 0x004a4740
// name: inferred - sends the message 0x73 when another 500 units of time have passed
void RaceMessages::SetTime(int time)
{
	int next = (m_time / 500 + 1) * 500;
	if (time >= next && m_time < next)
	{
		RaceTimeMessage message;
		m_time = next;
		for (int i = 0; i < m_nodes.GetCount(); i++)
		{
			if (!m_nodes[i]->m_connection)
			{
				message.m_numFrames[i] = 0;
				message.Disconnected(i) = true;
			}
			else
			{
				message.m_numFrames[i] = m_nodes[i]->m_numFrames;
				message.Disconnected(i) = m_nodes[i]->IsDisconnected();
			}
		}
		Send(&message);
	}
}

// FUNCTION: FLATOUT 0x004a4860
// name: inferred - constructor, sets the vtable 0x663f2c. For this machine
RaceMessageNode::RaceMessageNode()
	: m_connection(NULL), m_messages(NULL), m_active(false), m_unk490(true), m_numFrames(0), m_unk52C(true), m_unk52D(true)
{
}

// FUNCTION: FLATOUT 0x004a4920
// name: inferred - constructor, sets the vtable 0x663f2c. For another machine
RaceMessageNode::RaceMessageNode(RaceMessages *messages, NetworkConnection *connection)
	: m_connection(connection), m_messages(messages), m_active(false), m_unk490(true), m_numFrames(0), m_unk52C(true), m_unk52D(true)
{
	m_messages->m_nodes.Add(this);
}

// FUNCTION: FLATOUT 0x004a49c0
// name: inferred - called by RaceMessages::Start 0x4a3f70
void RaceMessageNode::Start()
{
	m_numFrames = 0;
	m_queue.Clear();
	m_active = true;
	m_lost = false;
	m_lostSent = false;
	m_forwardTo = -1;
	m_receivers.Clear();
	m_relay = -1;
	m_lostTime = -1;
	m_unk490 = false;
	m_unk52C = false;
	m_unk52D = false;
	for (int i = 0; i < 12; i++)
	{
		m_states[i].m_frame = 0;
		m_states[i].m_disconnected = true;
	}
}

// FUNCTION: FLATOUT 0x004a4a50
// name: inferred - called by RaceMessages::Stop 0x4a4040
void RaceMessageNode::Stop()
{
	m_active = false;
	m_queue.Clear();
	m_numFrames = 0;
	m_lost = false;
	m_lostSent = false;
	m_lostTime = 0;
	m_forwardTo = -1;
	m_receivers.Clear();
	m_unk490 = true;
	m_unk52C = true;
	m_unk52D = true;
}

// FUNCTION: FLATOUT 0x004a4ad0
// name: inferred - handles the messages about the nodes and puts the others in the queue
void RaceMessageNode::Receive(const NetworkMessage *message, int connection, bool forwarded)
{
	if (m_connection)
	{
		if (m_relay == -1 && connection != m_connection->m_id)
			return;
		if (m_relay != -1 && m_relay != connection)
			return;
	}
	if (message->m_type == 0x72)
	{
		for (int i = 0; i < 12; i++)
			m_connections[i] = ((RaceStartMessage *)message)->m_connections[i];
	}
	if (message->m_type == 0x7D)
	{
		RelayMessage *relay = (RelayMessage *)message;
		if (!forwarded)
		{
			int index = m_messages->FindNode(relay->m_connection);
			if (index != -1)
				m_messages->m_nodes[index]->Receive(message, connection, true);
		}
		else if (FindReceiver(relay->m_connection) == m_receivers.GetEnd())
			m_receivers.Add(RaceMessageReceiver(connection, relay->m_frame));
	}
	if (message->m_type == 0x7E)
	{
		ConnectionMessage *stop = (ConnectionMessage *)message;
		if (!forwarded)
		{
			int index = m_messages->FindNode(stop->m_connection);
			if (index != -1)
				m_messages->m_nodes[index]->Receive(message, connection, true);
		}
		else
			m_receivers.Remove(FindReceiver(stop->m_connection));
	}
	if (m_forwardTo != -1 && !forwarded)
	{
		int index = m_messages->FindNode(m_forwardTo);
		if (index != -1)
			m_messages->m_nodes[index]->Receive(message, connection, true);
		return;
	}
	if (message->m_type == 0x7F)
	{
		m_forwardTo = ((ConnectionMessage *)message)->m_connection;
		return;
	}
	if (message->m_type == 0x80)
	{
		m_forwardTo = -1;
		return;
	}
	if (message->m_type == 0x75)
	{
		m_unk52C = true;
		return;
	}
	if (message->m_type == 0x76)
	{
		m_unk52D = true;
		m_unk530 = m_numFrames;
		return;
	}
	if (message->m_type == 0x73)
	{
		++m_numFrames;
		if (m_connection)
		{
			RaceTimeMessage *time = (RaceTimeMessage *)message;
			for (int i = 0; i < 12; i++)
			{
				int index = m_messages->FindNode(m_connections[i]);
				if (index != -1)
				{
					m_states[index].m_frame.Unwrap(time->m_numFrames[i]);
					m_states[index].m_disconnected = time->Disconnected(i);
				}
			}
		}
	}
	m_queue.Add(message);
}

// FUNCTION: FLATOUT 0x004a4d90
// name: inferred - passes on the messages of this node, at the end one that the machine is gone
void RaceMessageNode::SendToReceivers()
{
	if (!m_active)
		return;
	if (!IsDisconnected())
	{
		for (unsigned int i = 0; i < m_receivers.GetCount(); i++)
		{
			while (m_numFrames > m_receivers[i].m_frame)
			{
				m_queue.SetSendFrame(m_receivers[i].m_frame);
				for (NetworkMessage *message = m_queue.GetNextToSend(); message; message = m_queue.GetNextToSend())
				{
					NetworkLock transport(g_network->m_transport);
					transport->Send(m_receivers[i].m_connection, message, 1);
				}
				++m_receivers[i].m_frame;
			}
		}
	}
	if (m_lost && m_lostTime != -1 && !m_lostSent)
	{
		ConnectionLostMessage lost(m_connection->m_id, m_lostTime);
		m_queue.Add(&lost);
		RaceTimeMessage time;
		for (int i = 0; i < 12; i++)
		{
			time.m_numFrames[i] = 0;
			time.Disconnected(i) = true;
		}
		m_queue.Add(&time);
		++m_numFrames;
		m_lostSent = true;
	}
}

// FUNCTION: FLATOUT 0x004a4f90
// name: inferred - gets the messages of this node from another machine, -1 for the machine itself
void RaceMessageNode::SetRelay(int connection)
{
	if (m_relay == connection)
		return;
	if (connection == -1)
	{
		m_queue.ClearWriteFrame();
		ConnectionMessage message(0x7E, m_connection->m_id);
		NetworkLock transport(g_network->m_transport);
		transport->Send(m_relay, &message, 1);
	}
	else
	{
		m_queue.ClearWriteFrame();
		RelayMessage message(m_connection->m_id, m_numFrames + 1);
		NetworkLock transport(g_network->m_transport);
		transport->Send(connection, &message, 1);
	}
	m_relay = connection;
}

// FUNCTION: FLATOUT 0x004a50a0
// name: inferred - constructor, sets the vtable 0x663f24
RaceMessageQueue::RaceMessageQueue()
{
	Clear();
}

// FUNCTION: FLATOUT 0x004a5110
// name: inferred - destructor, sets the vtable 0x663f24
RaceMessageQueue::~RaceMessageQueue()
{
	Clear();
}

// FUNCTION: FLATOUT 0x004a5160
// name: inferred - copies a message, 0x73 starts the next frame
bool RaceMessageQueue::Add(const NetworkMessage *message)
{
	if (message->m_type == 0x73)
	{
		m_writeFrame++;
		ClearWriteFrame();
		return true;
	}
	int size = message->GetSize();
	NetworkMessage *copy = (NetworkMessage *)g_raceMessageHeap.Alloc(size);
	if (copy)
	{
		memcpy(copy, message, size);
		m_frames[m_writeFrame % NUM_FRAMES].Add(copy);
	}
	return true;
}

// FUNCTION: FLATOUT 0x004a5210
// name: inferred - next message of the finished frames, NULL at the end
NetworkMessage *RaceMessageQueue::GetNextToSend()
{
	while (m_sendFrame != m_writeFrame)
	{
		NetworkMessage *message = m_frames[m_sendFrame % NUM_FRAMES].GetNextToSend();
		if (message)
			return message;
		SetSendFrame(m_sendFrame + 1);
	}
	return NULL;
}

// FUNCTION: FLATOUT 0x004a5290
// name: inferred - gives the memory of all messages back
void RaceMessageFrame::Clear()
{
	for (int i = 0; i < m_count; i++)
		g_raceMessageHeap.Free(m_messages[i], m_messages[i]->GetSize());
	if (m_messages)
		g_raceMessageHeap.Free(m_messages, (m_count / 8 + 1) * 8 * sizeof(NetworkMessage *));
	m_count = 0;
	m_position = 0;
	m_sendPosition = 0;
	m_messages = NULL;
}

// FUNCTION: FLATOUT 0x004a52f0
// name: inferred - appends a message, the list grows by 8
void RaceMessageFrame::Add(NetworkMessage *message)
{
	if (m_count % 8 == 0)
	{
		int size = m_count / 8 * 8 * sizeof(NetworkMessage *);
		m_messages = (NetworkMessage **)g_raceMessageHeap.Realloc(m_messages, size, size + 8 * sizeof(NetworkMessage *));
	}
	m_messages[m_count] = message;
	m_count++;
}
