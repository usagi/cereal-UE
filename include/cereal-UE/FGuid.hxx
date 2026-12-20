#pragma once
#include "detail/Config.hxx"

namespace cereal
{
  template < typename A >
  inline std::string save_minimal( const A&, const FGuid& in )
  {
    char buf[ 37 ];
    std::snprintf(
      buf,
      sizeof( buf ),
      "%08x-%04x-%04x-%04x-%04x%08x",
      static_cast< std::uint32_t >( in.A ),
      static_cast< std::uint32_t >( ( in.B >> 16 ) & 0xFFFFu ),
      static_cast< std::uint32_t >( in.B & 0xFFFFu ),
      static_cast< std::uint32_t >( ( in.C >> 16 ) & 0xFFFFu ),
      static_cast< std::uint32_t >( in.C & 0xFFFFu ),
      static_cast< std::uint32_t >( in.D )
    );
    return std::string( buf, 36 );
  }

  template < typename A >
  inline void load_minimal( const A&, FGuid& out, const std::string& v )
  {
    if ( ! FGuid::Parse( ue_detail::utf8_to_fstring( v ), out ) )
      out.Invalidate();
  }
}
