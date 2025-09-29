/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Base.hpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anikoyan <anikoyan@student.42yerevan.am>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/29 22:26:13 by anikoyan          #+#    #+#             */
/*   Updated: 2025/09/29 22:50:49 by anikoyan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

class Base
{
  private:
    Base(const Base& other);
    const Base& operator=(const Base& other);

  protected:
    Base();

  public:
    virtual ~Base();
};
