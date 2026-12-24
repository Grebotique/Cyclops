#include <Communication/ProtobufEnetHost.hpp>
#include <EntryPoints/CDFRExternal.hpp>
#include <EntryPoints/CDFRInjectedInternal.hpp>
#include <opencv2/core/quaternion.hpp>
#include <Transport/ConnectionToken.hpp>
#include <gd_ocv.pb.h>

ProtobufEnetHost::ProtobufEnetHost(int inPort)
	:port(inPort), transport(inPort)
{
	GOOGLE_PROTOBUF_VERIFY_VERSION;
}

ProtobufEnetHost::~ProtobufEnetHost()
{
	google::protobuf::ShutdownProtobufLibrary();
}

NetworkVector3D *VectorToEnet(cv::Vec3d pos, google::protobuf::Arena *arena = nullptr)
{
	NetworkVector3D *obj = google::protobuf::Arena::Create<NetworkVector3D>(arena);
	obj->set_x(pos[0]);
	obj->set_y(pos[1]);
	obj->set_z(pos[2]);
	return obj;
}

NetworkQuaternion *RotationToEnet(cv::Matx33d rot, google::protobuf::Arena *arena = nullptr)
{
	NetworkQuaternion *obj = google::protobuf::Arena::Create<NetworkQuaternion>(arena);
	cv::Quatd quat = cv::Quatd::createFromRotMat(rot);
	obj->set_x(quat.x);
	obj->set_y(quat.y);
	obj->set_z(quat.z);
	obj->set_w(quat.w);
	return obj;
}

NetworkTransform3D *AffineToEnet(cv::Affine3d pos, google::protobuf::Arena *arena = nullptr)
{
	NetworkTransform3D *obj = google::protobuf::Arena::Create<NetworkTransform3D>(arena);
	auto position = VectorToEnet(pos.translation(), arena);
	obj->set_allocated_position(position);
	auto quat = RotationToEnet(pos.rotation(), arena);
	obj->set_allocated_rotation(quat);
	return obj;
	
}

void ProtobufEnetHost::ThreadEntryPoint()
{
	int lastExternalBufferIndex = -1;
	while (!killed)
	{
		auto clients = transport.GetClients();
		if (ExternalRunner && clients.size() > 0)
		{
			int bufferidx = ExternalRunner->GetReadBufferIndex();
			if (bufferidx != lastExternalBufferIndex)
			{
				lastExternalBufferIndex = bufferidx;
				
				auto now = ObjectData::Clock::now();
				auto features = ExternalRunner->GetFeatureData();
				auto objects = ExternalRunner->GetObjectData();
				google::protobuf::Arena arena;
				ocv_gd *data_to_send = google::protobuf::Arena::Create<ocv_gd>(&arena);
				auto detections = google::protobuf::Arena::Create<ArucoDetections>(&arena);
				data_to_send->unsafe_arena_set_allocated_aruco_detections(detections);
				for (size_t i = 0; i < objects.size(); i++)
				{
					auto &object = objects[i];
					auto aod = detections->add_detections();
					aod->set_name(object.name);
					aod->unsafe_arena_set_allocated_position(AffineToEnet(object.location, &arena));
					if (object.metadata)
					{
						aod->set_metadata(object.metadata.dump());
					}
					std::chrono::microseconds age = std::chrono::duration_cast<std::chrono::microseconds>(now - object.LastSeen);
					aod->set_age_us(age.count());
				}
				auto bindata = data_to_send->SerializeAsString();
				for (auto &&i : clients)
				{
					//use token send as we don't need the multiple channels since data goes through channel 0
					i->Send(bindata.data(), bindata.length());
				}
			}
		}
	}
}