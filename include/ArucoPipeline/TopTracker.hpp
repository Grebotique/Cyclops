#pragma once

#include <ArucoPipeline/TrackedObject.hpp>
#include <optional>

//Robot top traker, delivered by Eurobot
class TopTracker : public TrackedObject
{
private:
	std::optional<double> ExpectedHeight;
	bool Robot;
public:
	TopTracker(int MarkerIdx, double MarkerSize, std::string InName, std::optional<double> InExpectedHeight, bool InRobot, int MarkerTolerance = 1);
	~TopTracker();

	virtual cv::Affine3d GetObjectTransform(const CameraFeatureData& CameraData, float& Surface, float& ReprojectionError, 
		std::map<int, ArucoCornerArray> &ReprojectedCorners) override;
		
	virtual std::vector<ObjectData> ToObjectData() const override;
};