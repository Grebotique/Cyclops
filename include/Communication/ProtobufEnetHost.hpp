#pragma once

#include <Transport/EnetTransport.hpp>

class ProtobufEnetHost : public Task
{
private:
	int port;
	EnetTransport transport;
public:
	class CDFRExternal* ExternalRunner = nullptr;
	class CDFRInjectedInternal* InternalRunner = nullptr;
	ProtobufEnetHost(int inPort);
	~ProtobufEnetHost();

	virtual void ThreadEntryPoint() override;
};


