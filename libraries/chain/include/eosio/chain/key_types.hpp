#pragma once
#include <eosio/chain/types.hpp>

namespace eosio::chain {

   // Public key and signature variant index. Not counted in num_supported_key_types:
   // that counter is the recoverable key types, and Falcon has no public-key recovery.
   inline constexpr size_t f512_key_type = fc::get_index<public_key_type::storage_type, fc::f512::public_key_shim>();
   static_assert(f512_key_type == 5);
   static_assert(f512_key_type == fc::get_index<signature_type::storage_type, fc::f512::signature_shim>());

   inline constexpr bool is_f512_key_type(size_t which) {
      return which == f512_key_type;
   }

   inline constexpr bool is_supported_key_type(size_t which, uint32_t num_supported_key_types) {
      return which < num_supported_key_types || is_f512_key_type(which);
   }

   // FN-DSA-512 signs transactions only, never blocks.
   inline constexpr bool is_block_signing_key_type(size_t which) {
      return !is_f512_key_type(which);
   }

}
