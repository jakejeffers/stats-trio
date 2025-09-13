let parse_ints argv =
  let rec loop i acc =
    if i >= Array.length argv then List.rev acc
    else loop (i+1) ((int_of_string argv.(i)) :: acc)
  in
  loop 1 []

let mean lst =
  match lst with
  | [] -> 0.0
  | _ ->
    let sum = List.fold_left ( + ) 0 lst in
    float_of_int sum /. float_of_int (List.length lst)

let median lst =
  let sorted = List.sort compare lst in
  let n = List.length sorted in
  if n = 0 then 0.0
  else if n mod 2 = 1 then float_of_int (List.nth sorted (n/2))
  else
    let a = List.nth sorted (n/2 - 1)
    and b = List.nth sorted (n/2) in
    (float_of_int (a + b)) /. 2.0

let modes lst =
  let sorted = List.sort compare lst in
  let rec pass1 prev cnt maxc = function
    | [] -> max cnt maxc
    | x::xs ->
      if x = prev then pass1 prev (cnt+1) maxc xs
      else pass1 x 1 (max cnt maxc) xs
  in
  match sorted with
  | [] -> []
  | h::t ->
    let maxc = pass1 h 1 1 t in
    let rec pass2 prev cnt acc = function
      | [] ->
        let acc = if cnt = maxc then prev::acc else acc in
        List.rev acc
      | x::xs ->
        if x = prev then pass2 prev (cnt+1) acc xs
        else
          let acc = if cnt = maxc then prev::acc else acc in
          pass2 x 1 acc xs
    in
    pass2 h 1 [] t

let () =
  let ints =
    try parse_ints Sys.argv
    with _ ->
      prerr_endline "Usage: stats <ints...>"; exit 1
  in
  let sorted = List.sort compare ints in
  let print_list l =
    print_string "["; List.iteri (fun i x ->
      if i > 0 then print_string ", ";
      print_int x) l; print_string "]"
  in
  print_string "Input (sorted): "; print_list sorted; print_endline "";
  Printf.printf "Mean: %.6f\n" (mean ints);
  Printf.printf "Median: %.6f\n" (median ints);
  print_string "Mode: "; print_list (modes ints); print_endline ""
