#pragma once

#include <eosio/asset.hpp>
#include <eosio/eosio.hpp>
#include <ra.system/ra.system.hpp>

#include <string>

namespace rasystem {
   class system_contract;
}

namespace eosio {

   using std::string;
   /**
    * The ra.fees smart contract collects system fees (RAM, namebid, powerup). Half is transferred to ra.revenue. The rest stays here, or is donated to REX when REX is on.
    *
    * This contract serves as an essential component for inclusion in system-level unit tests.
    *
    * A comprehensive implementation of the ra.fees contract can be accessed at EOS Network Foundation GitHub repository.
    * https://github.com/eosnetworkfoundation/ra.fees
    */
   class [[eosio::contract("ra.fees")]] fees : public contract {
      public:
         using contract::contract;

         // Half of each incoming system fee. The rest stays here, or is donated to REX when REX is on.
         static constexpr name revenue_account{"ra.revenue"_n};
         static constexpr uint16_t work_share = 5000;

         [[eosio::on_notify("ra.token::transfer")]]
         void on_transfer( const name from, const name to, const asset quantity, const string memo );

         [[eosio::action]]
         void noop();
   };

}
