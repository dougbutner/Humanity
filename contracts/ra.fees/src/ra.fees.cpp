#include <ra.fees/ra.fees.hpp>

namespace eosio {

void fees::on_transfer( const name from, const name to, const asset quantity, const string memo )
{
   if ( to != get_self() ) {
      return;
   }

   asset work{ (quantity.amount * work_share) / 10000, quantity.symbol };
   if ( work.amount > 0 && is_account( revenue_account ) ) {
      action( permission_level{ get_self(), "active"_n },
              get_first_receiver(),
              "transfer"_n,
              std::make_tuple( get_self(), revenue_account, work, std::string( "work share" ) ) )
         .send();
   }

   asset rest = quantity - work;
   if ( rest.amount > 0 && rasystem::system_contract::rex_available() ) {
      rasystem::system_contract::donatetorex_action donatetorex( "ra"_n, { get_self(), "active"_n });
      donatetorex.send(get_self(), rest, memo);
   }
}

void fees::noop()
{
   require_auth( get_self() );
}

} /// namespace eosio
