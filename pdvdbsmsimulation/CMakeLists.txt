cet_build_plugin(HepMCFileGen art::module
        LIBRARIES
        larcore::ServiceUtil
        larcore::Geometry_Geometry_service
        larcorealg::Geometry
        larcoreobj::SummaryData
        larcoreobj::SimpleTypesAndConstants
        lardataobj::RecoBase
        lardataobj::RawData
        nusimdata::SimulationBase
        art::Framework_Core
        art::Framework_Principal
        art::Framework_Services_Registry
        art::Persistency_Common
        art_root_io::tfile_support
        art_root_io::TFileService_service
        canvas::canvas
        messagefacility::MF_MessageLogger
        fhiclcpp::fhiclcpp
        fhiclcpp::types
        cetlib::cetlib
        cetlib_except::cetlib_except
        ROOT::Core
        ROOT::Hist
        ROOT::Physics
        ROOT::Tree
        BASENAME_ONLY
)
cet_build_plugin(PDVDActiveVolumeFilter art::filter
    LIBRARIES
    larcore::Geometry_Geometry_service
    larcorealg::Geometry
    nusimdata::SimulationBase
    art::Framework_Core
    art::Framework_Principal
    art::Framework_Services_Registry
    messagefacility::MF_MessageLogger
    fhiclcpp::fhiclcpp
    cetlib::cetlib
    cetlib_except::cetlib_except
)


install_headers()
install_source()
install_fhicl()
