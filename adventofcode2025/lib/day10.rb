# Machine
class Mac
  attr_accessor :lights, :buttons, :jolts
  # Find the lowest combination of button pushing to get the lights on
  def solve_buttons()
    limit = 1 << (@buttons.length)
    comb = 0
    min_buttons = @buttons.length
    while comb < limit do
      if self.push_buttons(comb) == 0
        # count bits in one
        bits = 0
        x = comb
        while x > 0 do 
          if x & 1 == 1
            bits += 1
          end
          x = x >> 1
        end
        if min_buttons > bits
          min_buttons = bits
        end
      end
      comb += 1
    end
    return min_buttons
  end
  # simulate pushing a combination of buttons - encoded in the bits of
  # an integer
  def push_buttons(comb)
    res = @lights
    buttons.each_with_index do |bt, i|
      # if the ith bit is 1
      if (comb >> i) & 1 == 1
        res ^= bt
      end
    end
    return res
  end
end

class Red
  attr_accessor :tableau, :buttons, :jolts, :bn, :jn
  def setup_tableau()
    @bn = @buttons.length
    @jn = @jolts.length
    # two lines per equation, plus one for Z, one for A
    # @tableau = Array.new(2 * @jolts.length + 2) {
    @tableau = Array.new(@jolts.length + 2) {
      # One colum per button var, plus 3 times per equation, one for RHS (A, Z cols are redundant)
      # Array.new(@bn + 3 * @jn + 1, 0)
      Array.new(@bn + 1, 0)
    }
    # first - button columns
    @buttons.each_with_index do |b, c|
      b.each do |r|
        @tableau[r][c] = 1
        # And a duplicate for the second equations
        # @tableau[r + @jn][c] = 1
      end
    end
    # Last column - jolts
    @jolts.each_with_index do |jolt, r|
      @tableau[r][-1] = jolt
      # A duplicate for second equations
      # @tableau[r + @jn][-1] = jolt
    end
    
    @buttons.each_with_index do |b, c|
      # Second to last row Z - b0 - b1 - b2 ...
      @tableau[-2][c] = -1
      # Last row A = a0 + a1 + a2 ...
      # A + equation 1 + equation 2... -> jolts added per button
      @tableau[-1][c] = b.length
    end
    # Starting distance
    # A = eq1 + eq2.. = sum(buttons) + sum(vars) + sum(jolts)
    @tableau[-1][-1] = @jolts.sum
  end

  # Get the pivot col -> largest coef in A-row
  def find_pivot(row=-1)
    max_val = @tableau[row][0...@bn].max
    pivot_col = @tableau[row][0...@bn].index(max_val)

    # Get the pivot row -> smallest non-zero, non-inf division of C / coef
    min_val = 100000
    pivot_row = 0
    for r in (0...@jn) do
      if @tableau[r][pivot_col] != 0
        val = tableau[r][-1] / tableau[r][pivot_col]
        if val > 0 && val < min_val
          min_val = val
          pivot_row = r
        end
      end
    end
    # print("min_val=#{min_val}\n")
    # print("pivot v=#{@tableau[pivot_row][pivot_col]}\n")
    return pivot_row, pivot_col
  end

  # find non zero column value
  def find_nonzero(row, col)
    for row in (row...@jn)
      if @tableau[row][col] != 0
        return row
      end
    end
    return nil
  end

  def swap_rows(r1, r2)
    for c in (0...@tableau[r1].length)
      @tableau[r1][c], @tableau[r2][c] = @tableau[r2][c], @tableau[r1][c]
    end
  end

  # Gaussian reduction
  def reduce(pivot_row, pivot_col)
    # normalize row
    k = @tableau[pivot_row][pivot_col].to_f
    for c in (0...@tableau[pivot_row].length) do
      @tableau[pivot_row][c] /= k
    end
    # reduce other rows
    for r in (0...@tableau.length) do
      if r != pivot_row && @tableau[r][pivot_col] != 0
        k = -@tableau[r][pivot_col]
        for c in (0...@tableau[r].length) do 
          @tableau[r][c] += k*@tableau[pivot_row][c]
        end
      end
    end
    return @tableau[-1][-1]
  end

  def tprint()
    print("\n")
    @tableau.each { |r| print("#{r.map{|c| c.to_f.to_s.rjust(5)}.join(" ")}\n") }
  end

  # Find a solution given the value of free variables (a Hash i -> vali for each bi that's still free)
  def solution(free_vars)
    # Express solution as Bound Vars = C - FreeVars x (Free Cols)
    sol = []
    for c in (0...@bn)
      if free_vars.key?(c)
        bi = free_vars[c]
      else
        # Find the only 1 in column for Bi
        r = (0...@jn).select{|i| @tableau[i][c] == 1}.first
        # Get the constant
        bi = @tableau[r][-1]
        # Substract the free variables
        x = free_vars.map{|fc, fv| @tableau[r][fc] * fv}.sum
        bi -= x
      end
      sol.push(bi)
    end
    return sol
  end

  # Compare against the jolts array
  def verify_solution(sol)
    res = Array.new(@jn, 0)
    sol.each_with_index do |b, i|
      button = @buttons[i]
      for x in button
        res[x] += b
      end
    end
    # print("res = #{res}\n")
    return res == @jolts
  end
end


module Day10
  
  def self.parse_line(line)
    parts = line.split(" ")
    ligths_arr = parts[0][1...-1]
    lights = 0
    ligths_arr.each_char.with_index do |c, i|
      lights |= 1 << i if c == "#"
    end

    buttons_arr = parts[1...-1].map{|b| b[1...-1].split(",").map(&:to_i)}
    buttons = buttons_arr.map{ |bt|
      # each button becomes an encoding of wich bits it turns on / off
      bt.map{|b| 1 << b}.reduce(0){|x,y| x | y}
    }

    jolts = parts[-1][1...-1].split(",").map(&:to_i)
    return lights, buttons, jolts
  end

  def self.parse_input(lines)
    return lines.map{|line| 
      lights, buttons, jolts = self.parse_line(line)
      m = Mac.new()
      m.lights = lights
      m.buttons = buttons
      m.jolts = jolts
      m
    }
  end

  def self.part1(lines)
    machines = self.parse_input(lines)
    machines.map{|mac| mac.solve_buttons() }.sum
  end


  def self.parse_line2(line)
    parts = line.split(" ")
    # ignore lites

    buttons = parts[1...-1].map{|b| b[1...-1].split(",").map(&:to_i)}
    jolts = parts[-1][1...-1].split(",").map(&:to_i)
    return buttons, jolts
  end

  def self.parse_input2(lines)
    return lines.map{|line| 
      buttons, jolts = self.parse_line2(line)
      m = Red.new()
      m.buttons = buttons
      m.jolts = jolts
      m
    }
  end

  def self.find_minimum(red)
    red.setup_tableau
    # 1st part Gaussian reduction
    r = 0
    free_cols = []
    for c in (0...red.bn) do
      r2 = red.find_nonzero(r, c)
      if r2 == nil
        # print("c = #{c} Couldn't find a nonzero")
        # red.tprint()
        free_cols.push(c)
        next
      end
      # if different - swap
      if r2 != r
        red.swap_rows(r2, r)
      end
      red.reduce(r, c)
      
      r += 1
    end
    # red.tprint()
    # 2nd part brute-force free variables
    # Each var cannot exceed the max of the constants
    maxC = red.jolts.max + 1
    # Brute force the free variables.
    best_sol = nil
    min_cost = nil
    fvars = free_cols.each.map{|c| [c, 0]}.to_h
    print("freevars = #{free_cols}, maxC=#{maxC}, iterations = #{maxC**fvars.length}\n")
    # No free variables
    if free_cols.empty?
      sol = red.solution({})
      cost = sol.sum
      return sol, cost
    end
    n = 0
    while n < 1000000
      n += 1
      # print("#{fvars}\n")
      sol = red.solution(fvars)
      # discard negatives / non-integers
      if sol.all?{|x| x >= 0} && sol.all?{|x| x % 1.0 == 0.0}
        cost = sol.map(&:to_i).sum
        if min_cost == nil || cost < min_cost
          min_cost = cost
          best_sol = sol.map(&:to_i)
          # TODO break on first solution
          # break
        end
      end
      # reached the end
      if fvars.values.all?{|x| x == maxC - 1 }
        break
      end
      # advance solution once
      for c in fvars.keys
        fvars[c] += 1
        # print("  #{fvars} c=#{c} #{fvars[c]}\n")
        if fvars[c] < maxC
          break
        else
          fvars[c] = 0
        end
      end
    end
    return best_sol, min_cost
  end    

  def self.part2(lines)
    reds = self.parse_input2(lines)
    s = 0
    reds.each_with_index do |red, i|
      best_sol, min_cost = self.find_minimum(red)
      if min_cost == nil
        print("SOlution not found for:\n")
        print(lines[i])
        print("\n")
      else
        s += min_cost
      end
    end
    return s
  end
end
