////////////////////////////////////////////////////////////////////////
/// @file    PDVDActiveVolumeFilter_module.cc
/// @brief   Filter module that keeps only HNL gen events where the
///          decay vertex lands inside the NP02 active volume.
/// @author  Rohit Raut
/// @date    2026
////////////////////////////////////////////////////////////////////////
///


#include "art/Framework/Core/EDFilter.h"
#include "art/Framework/Core/ModuleMacros.h"
#include "art/Framework/Principal/Event.h"
#include "art/Framework/Services/Registry/ServiceHandle.h"
#include "messagefacility/MessageLogger/MessageLogger.h"
#include "fhiclcpp/ParameterSet.h"

#include "nusimdata/SimulationBase/MCTruth.h"
#include "nusimdata/SimulationBase/MCParticle.h"
#include "larcore/Geometry/Geometry.h"

#include <vector>
#include <string>
#include <limits>

namespace pdvd{
    class PDVDActiveVolumeFilter: public art::EDFilter{
	public: 
	    explicit PDVDActiveVolumeFilter(fhicl::ParameterSet const& p);
	    bool filter(art::Event& e) override;
	    void beginJob() override;
	private:
	    art::InputTag fMCTruthLabel;
	    bool fDebug;

	    double fXMin, fXMax;
	    double fYMin, fYMax;
	    double fZMin, fZMax;

	    int fNTotal;
	    int fNPassed;
    };

    PDVDActiveVolumeFilter::PDVDActiveVolumeFilter(fhicl::ParameterSet const& p)
	:EDFilter{p}, 
	fMCTruthLabel{p.get<art::InputTag>("MCTruthLabel", "generator")}, 
	fDebug{p.get<bool>("Debug", false)},
	fXMin{0}, fXMax{0}, 
	fYMin{0}, fYMax{0}, 
	fZMin{0}, fZMax{0}, 
	fNTotal{0}, 
	fNPassed{0}
    {}

    void PDVDActiveVolumeFilter::beginJob()
    {
	art::ServiceHandle<geo::Geometry const> geom;
	
	double xMin =  std::numeric_limits<double>::max();
	double xMax = -std::numeric_limits<double>::max();
    	double yMin =  std::numeric_limits<double>::max();
    	double yMax = -std::numeric_limits<double>::max();
    	double zMin =  std::numeric_limits<double>::max();
    	double zMax = -std::numeric_limits<double>::max();

	//looking looping hrough the Geom now
	for(geo::TPCGeo const& tpc : geom->Iterate<geo::TPCGeo>()){
	    auto const centre = tpc.GetCenter();
	    double hw = tpc.HalfWidth();
	    double hh = tpc.HalfHeight();
	    double hl = 0.5 * tpc.Length();

	    xMin = std::min(xMin, centre.X() - hw);
	    xMax = std::max(xMax, centre.X() + hw);
            yMin = std::min(yMin, centre.Y() - hh);
            yMax = std::max(yMax, centre.Y() + hh);
            zMin = std::min(zMin, centre.Z() - hl);
            zMax = std::max(zMax, centre.Z() + hl);
	}
	fXMin = xMin; fXMax = xMax;
	fYMin = yMin; fYMax = yMax;
	fZMin = zMin; fZMax = zMax;

	mf::LogInfo("PDVDActiveVolumeFilter")<<"Active Volume (cm): "<<" X = ["<<fXMin<<" , "<<fXMax<<"], Y = ["<<fYMin<<","<<fYMax<<"], Z = ["<<fZMin<<","<<fZMax<<"]"; 
    }
    bool PDVDActiveVolumeFilter::filter(art::Event& e){
	++fNTotal;
	auto const& mcTruthVec = *e.getValidHandle<std::vector<simb::MCTruth>>(fMCTruthLabel);
	for(auto const& truth: mcTruthVec){
	    for(int i = 0; i<truth.NParticles(); ++i){
		auto const& particle = truth.GetParticle(i);
		if(particle.StatusCode() !=1 ) continue;
		double x = particle.Vx();
		double y = particle.Vy();
		double z = particle.Vz();

		bool inside = (x>fXMin && x<fXMax && y>fYMin && y<fYMax && z>fZMin && z<fZMax);

		if(fDebug){
		    mf::LogInfo("PDVDActiveVolumeFilter")<<"Event "<<e.id().event()<< " vertex (cm): X = "<<x<<", Y = "<<y<<", Z = "<<z<<(inside? "->>Pass": "->>Fail");
		}
		if(inside){
		    ++fNPassed;
		    mf::LogInfo("PDVDActiveVolumeFilter")<<"Event"<<e.id().event()<<" Passed, accpeted so far: "<<fNPassed<<"/"<<fNTotal; 
		    return true;
		}
	    }
	}
    return false;
    }
DEFINE_ART_MODULE(pdvd::PDVDActiveVolumeFilter)
}

