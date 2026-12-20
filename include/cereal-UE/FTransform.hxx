#pragma once
#include "detail/Config.hxx"
#include "FQuat.hxx"
#include "FVector.hxx"

namespace cereal
{
#if CEREAL_UE_IS_UE5
  template < typename A, typename T >
  inline void CEREAL_SAVE_FUNCTION_NAME( A& a, const UE::Math::TTransform< T >& in )
  {
    auto rot = in.GetRotation();
    auto trans = in.GetTranslation();
    auto scale = in.GetScale3D();
    a
    ( make_nvp( "Rotation", rot )
    , make_nvp( "Translation", trans )
    , make_nvp( "Scale3D", scale )
    );
  }

  template < typename A, typename T >
  inline void CEREAL_LOAD_FUNCTION_NAME( A& a, UE::Math::TTransform< T >& out )
  {
    UE::Math::TQuat< T > rot;
    UE::Math::TVector< T > trans;
    UE::Math::TVector< T > scale;
    a
    ( make_nvp( "Rotation", rot )
    , make_nvp( "Translation", trans )
    , make_nvp( "Scale3D", scale )
    );
    out.SetComponents( rot, trans, scale );
  }
#else
  template < typename A >
  inline void CEREAL_SAVE_FUNCTION_NAME( A& a, const FTransform& in )
  {
    FQuat rot = in.GetRotation();
    FVector trans = in.GetTranslation();
    FVector scale = in.GetScale3D();
    a
    ( make_nvp( "Rotation", rot )
    , make_nvp( "Translation", trans )
    , make_nvp( "Scale3D", scale )
    );
  }

  template < typename A >
  inline void CEREAL_LOAD_FUNCTION_NAME( A& a, FTransform& out )
  {
    FQuat rot;
    FVector trans;
    FVector scale;
    a
    ( make_nvp( "Rotation", rot )
    , make_nvp( "Translation", trans )
    , make_nvp( "Scale3D", scale )
    );
    out.SetComponents( rot, trans, scale );
  }
#endif
}
