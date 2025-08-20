#include <math.hpp>

struct IKParams {
Vector2<double> base;
double link1Length;
double link2Length;
Vector2<double> target;
double joint1MinAngle = -M_PI/2;
double joint1MaxAngle = M_PI/2;
double joint2MinAngle = -M_PI/2;
double joint2MaxAngle = M_PI/2;
int maxIterations = 10;
double tolerance = 1e-3;
};

struct IKResult {
double joint1;
double joint2;
bool reachable;
int iterations;
};

IKResult solveFABRIK(const IKParams& params) {
IKResult result = {0, 0, false, 0};


Vector2<double> joints[3];

joints[0] = params.base;
joints[1] = params.base + Vector2<double>(params.link1Length, 0);
joints[2] = params.base + Vector2<double>(params.link1Length + params.link2Length, 0);

double totalLength = params.link1Length + params.link2Length;
double distToTarget = (params.target - params.base).getMagnitude();

result.reachable = distToTarget <= totalLength;

if (!result.reachable) {
    Vector2<double> direction = (params.target - params.base).getUnit();
    
    joints[1] = params.base + direction * params.link1Length;
    joints[2] = params.base + direction * totalLength;
} else {
    for (int iter = 0; iter < params.maxIterations; iter++) {
        double errorDist = (joints[2] - params.target).getMagnitude();
        if (errorDist < params.tolerance) {
            result.iterations = iter;
            break;
        }
        
        joints[2] = params.target;
        
        Vector2<double> dir21 = (joints[1] - joints[2]).getUnit();
        joints[1] = joints[2] + dir21 * params.link2Length;
        
        Vector2<double> link1Vec = joints[1] - joints[0];
        double link1Angle = atan2(link1Vec.y, link1Vec.x);
        
        if (link1Angle > params.joint1MaxAngle) link1Angle = params.joint1MaxAngle;
        if (link1Angle < params.joint1MinAngle) link1Angle = params.joint1MinAngle;
        
        joints[1] = joints[0] + Vector2<double>(cos(link1Angle), sin(link1Angle)) * params.link1Length;
        
        Vector2<double> link2Vec = joints[2] - joints[1];
        double link2Angle = atan2(link2Vec.y, link2Vec.x);
        double relativeAngle = link2Angle - link1Angle;
        
        while (relativeAngle > M_PI) relativeAngle -= 2 * M_PI;
        while (relativeAngle < -M_PI) relativeAngle += 2 * M_PI;
        
        if (relativeAngle > params.joint2MaxAngle) relativeAngle = params.joint2MaxAngle;
        if (relativeAngle < params.joint2MinAngle) relativeAngle = params.joint2MinAngle;
        
        double constrainedLink2Angle = link1Angle + relativeAngle;
        joints[2] = joints[1] + Vector2<double>(cos(constrainedLink2Angle), sin(constrainedLink2Angle)) * params.link2Length;
        
        joints[0] = params.base;
        
        Vector2<double> dir01 = (joints[1] - joints[0]).getUnit();
        joints[1] = joints[0] + dir01 * params.link1Length;
        
        link1Vec = joints[1] - joints[0];
        link1Angle = atan2(link1Vec.y, link1Vec.x);
        
        if (link1Angle > params.joint1MaxAngle) link1Angle = params.joint1MaxAngle;
        if (link1Angle < params.joint1MinAngle) link1Angle = params.joint1MinAngle;
        
        joints[1] = joints[0] + Vector2<double>(cos(link1Angle), sin(link1Angle)) * params.link1Length;
        
        Vector2<double> dir12 = (joints[2] - joints[1]).getUnit();
        joints[2] = joints[1] + dir12 * params.link2Length;
        
        link2Vec = joints[2] - joints[1];
        link2Angle = atan2(link2Vec.y, link2Vec.x);
        relativeAngle = link2Angle - link1Angle;
        
        while (relativeAngle > M_PI) relativeAngle -= 2 * M_PI;
        while (relativeAngle < -M_PI) relativeAngle += 2 * M_PI;
        
        if (relativeAngle > params.joint2MaxAngle) relativeAngle = params.joint2MaxAngle;
        if (relativeAngle < params.joint2MinAngle) relativeAngle = params.joint2MinAngle;
        
        constrainedLink2Angle = link1Angle + relativeAngle;
        joints[2] = joints[1] + Vector2<double>(cos(constrainedLink2Angle), sin(constrainedLink2Angle)) * params.link2Length;
        
        result.iterations = iter + 1;
    }
}

Vector2<double> link1Vec = joints[1] - joints[0];
result.joint1 = atan2(link1Vec.y, link1Vec.x);

Vector2<double> link2Vec = joints[2] - joints[1];
double link2Angle = atan2(link2Vec.y, link2Vec.x);
result.joint2 = link2Angle - result.joint1;

while (result.joint2 > M_PI) result.joint2 -= 2 * M_PI;
while (result.joint2 < -M_PI) result.joint2 += 2 * M_PI;

result.joint1 =  std::clamp(result.joint1,params.joint1MinAngle, params.joint1MaxAngle);
result.joint2 =  std::clamp(result.joint2,params.joint2MinAngle, params.joint2MaxAngle);

return result;


}