(*
  statistics.ml
  Functional implementation (OCaml) of mean, median, and mode
  calculations over a list of integers.

  MSCS-632-M30 - Assignment 7: Multi-Paradigm Problem Solving

  Design notes (functional paradigm):
   - The input list is never mutated; every helper returns a new
     value instead of modifying data in place.
   - List.map / List.fold_left / List.filter drive the computation
     instead of explicit loops or index-based iteration.
   - Sorting uses List.sort, which itself returns a new list rather
     than sorting in place.
*)

(* mean : int list -> float *)
let mean (data : int list) : float =
  let total = List.fold_left ( + ) 0 data in
  let count = List.length data in
  float_of_int total /. float_of_int count

(* median : int list -> float
   Sorts a copy of the input (original list is untouched) and folds
   the middle element(s) out functionally. *)
let median (data : int list) : float =
  let sorted = List.sort compare data in
  let n = List.length sorted in
  let arr = Array.of_list sorted in
  if n mod 2 = 1 then
    float_of_int arr.(n / 2)
  else
    let lower = arr.((n / 2) - 1) in
    let upper = arr.(n / 2) in
    float_of_int (lower + upper) /. 2.0

(* frequencies : int list -> (int * int) list
   Builds a (value, count) association list using fold_left instead
   of a mutable hashtable, keeping the implementation immutable. *)
let frequencies (data : int list) : (int * int) list =
  List.fold_left
    (fun acc x ->
       match List.assoc_opt x acc with
       | Some c -> (x, c + 1) :: List.remove_assoc x acc
       | None -> (x, 1) :: acc)
    [] data

(* mode : int list -> int list
   Returns every value that shares the maximum frequency. *)
let mode (data : int list) : int list =
  let freqs = frequencies data in
  let max_count =
    List.fold_left (fun acc (_, c) -> max acc c) 0 freqs
  in
  freqs
  |> List.filter (fun (_, c) -> c = max_count)
  |> List.map fst
  |> List.sort compare

let string_of_int_list (lst : int list) : string =
  "[" ^ String.concat ", " (List.map string_of_int lst) ^ "]"

let () =
  let data = [ 4; 8; 6; 5; 3; 8; 9; 2; 8; 5; 5; 7 ] in
  let sorted = List.sort compare data in

  Printf.printf "Dataset : %s\n" (string_of_int_list data);
  Printf.printf "Sorted  : %s\n" (string_of_int_list sorted);

  let m = mean data in
  let med = median data in
  let modes = mode data in
  let freqs = frequencies data in
  let max_count = List.fold_left (fun acc (_, c) -> max acc c) 0 freqs in

  Printf.printf "\n--- Statistics ---\n";
  Printf.printf "Mean    : %.4f\n" m;
  Printf.printf "Median  : %.4f\n" med;
  Printf.printf "Mode    : %s (occurs %d time(s))\n"
    (string_of_int_list modes) max_count
