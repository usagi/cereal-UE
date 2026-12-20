#pragma once

namespace cereal
{
  // Wire-identical to cereal's std::pair<K, V> ("first" / "second")
  template < typename A, typename K, typename V >
  inline void serialize( A& a, TTuple< K, V >& in )
  {
    a
    ( make_nvp( "first", in.Key )
    , make_nvp( "second", in.Value )
    );
  }
}
