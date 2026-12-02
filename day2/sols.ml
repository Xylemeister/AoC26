


let colormap = function 
| 'r' -> 0
| 'o' -> 1 
| 'y' -> 2
| 'g' -> 3
| 'b' -> 4
| 'v' -> 5
| _ -> 5

let compare_custom a b = 
  match a,b with 
  | 0, 0 -> 0
  | 0, _ -> -1 
  | _, 0 -> 1 
  | _, _ -> Int.compare b a 

let explode s = List.init (String.length s) (String.get s)

let solve input = 
  let rec aux cum pos = function 
  | [] ->  cum
  | h::t -> aux ((( h + 5 - pos) mod 6) + 1 + cum) (h) t;
in aux 0 0 input

let () = 
  let input = read_line () in
  let res = 
    input 
    |> explode 
    |> List.map colormap  
    |> List.sort compare_custom
    |> solve in
    Printf.printf "%d" res;
  print_newline ()


  




